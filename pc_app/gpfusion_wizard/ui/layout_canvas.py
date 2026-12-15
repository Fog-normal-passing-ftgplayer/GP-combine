"""240x135 逻辑画布：渲染并交互编辑「自定义」布局。

画布始终显示统一的用户自定义布局：4 个移动键 + 右侧按键组
（可增删）+ 可选街机摇杆，所有可见元素都可以直接拖动/选中。
"""
from __future__ import annotations

from PySide6.QtCore import Qt, QRectF, Signal
from PySide6.QtGui import QColor, QFont, QPainter, QPen
from PySide6.QtWidgets import QWidget

from ..layout_model import (
    GROUP_CLUSTER,
    GROUP_LEVER,
    GROUP_MOVE,
    GROUP_STATUS,
    STATUS_BATT,
    STATUS_KEYS,
    STATUS_NAMES,
    STATUS_TEXT,
    STATUS_WIFI,
    Btn,
    STATUS_TEXT_SAMPLE,
    STATUS_WIFI_ARCS,
    STATUS_WIFI_DOT_R,
    clamp_status,
    status_box,
    Layout,
)

COL_RING = QColor(150, 160, 175)
COL_KNOB = QColor(80, 200, 255)
COL_BG = QColor(21, 27, 39)




class LayoutCanvas(QWidget):
    item_moved = Signal(str, int, int, int)      # group, index, x, y
    lever_moved = Signal(int, int)               # x, y
    item_selected = Signal(str, int)             # group, index
    status_moved = Signal(str, int, int)         # key(text/batt/wifi), x, y

    def __init__(
        self,
        parent: QWidget | None = None,
        logical_size: tuple[int, int] = (240, 135),
        status_h: int = 0,
        res: str = "240x135",
    ) -> None:
        super().__init__(parent)
        self._lw, self._lh = logical_size
        self._res = res
        self._status_h = max(0, int(status_h))
        self.setMinimumSize(self._lw * 2, self._lh * 2)
        self.layout_data: Layout = Layout.preset()
        self.sel_group: str = GROUP_MOVE
        self.sel_index: int = 0
        self._drag: tuple[str, int] | None = None
        self.setMouseTracking(True)

    # ---------- 对外设置 ----------

    def set_layout(self, layout: Layout) -> None:
        self.layout_data = layout
        self.update()

    def set_resolution(self, res: str, width: int, height: int) -> None:
        """切分辨率时同步逻辑尺寸（原来只在构造时设一次，切屏后整体错位）。"""
        if (self._lw, self._lh, self._res) == (width, height, res):
            return
        self._lw, self._lh, self._res = width, height, res
        self.setMinimumSize(self._lw * 2, self._lh * 2)
        self._drag = None
        self.update()

    def set_selection(self, group: str, index: int) -> None:
        self.sel_group = group
        self.sel_index = index
        self.update()

    # ---------- 数据 ----------

    def _all_buttons(self) -> list[tuple[str, int, Btn]]:
        """可见按键：摇杆开启时移动键隐藏（摇杆捕获 D-Pad，与街机预设一致）。"""
        out: list[tuple[str, int, Btn]] = []
        if not self.layout_data.show_lever:
            out += [(GROUP_MOVE, i, b) for i, b in enumerate(self.layout_data.move)]
        out += [(GROUP_CLUSTER, i, b) for i, b in enumerate(self.layout_data.cluster)]
        return out

    # ---------- 状态栏元素 ----------

    @staticmethod
    def _status_key_at(idx: int) -> str:
        return STATUS_KEYS[max(0, min(len(STATUS_KEYS) - 1, idx))]

    def _status_pos(self):
        return self.layout_data.status_for(self._res, self._lw, self._lh)

    def _status_items(self) -> list[tuple[str, int, int]]:
        sp = self._status_pos()
        return [(k, sp.get(k)[0], sp.get(k)[1]) for k in STATUS_KEYS]

    @staticmethod
    def _status_box(key: str) -> tuple[int, int, int, int]:
        """相对锚点的包围盒；wifi 不对称（锚点是底部圆心）。"""
        return status_box(key)

    def _group_items(self, group: str) -> list[Btn]:
        if group == GROUP_MOVE:
            return self.layout_data.move
        if group == GROUP_CLUSTER:
            return self.layout_data.cluster
        return []

    # ---------- 输入历史导致的布局缩小（和固件 layoutScale 对齐）----------
    def _hist_k(self) -> float:
        return 0.78 if getattr(self, "hist_on", False) else 1.0

    def _hist_center(self) -> tuple[float, float]:
        # 固件：240 用 (120,70)，320 用 (SCR_CX, SCR_CY)
        if self._lw == 240:
            return (120.0, 70.0)
        return (self._lw / 2.0, self._lh / 2.0)

    def _to_unscaled(self, x: float, y: float) -> tuple[float, float]:
        k = self._hist_k()
        if k == 1.0:
            return x, y
        cx, cy = self._hist_center()
        return cx + (x - cx) / k, cy + (y - cy) / k

    def _show_lever(self) -> bool:
        return self.layout_data.show_lever

    def _scale(self) -> float:
        return min(self.width() / self._lw, self.height() / self._lh)

    def _origin(self) -> tuple[int, int]:
        s = self._scale()
        return (
            int((self.width() - self._lw * s) / 2),
            int((self.height() - self._lh * s) / 2),
        )

    def _to_logic(self, pos) -> tuple[int, int]:
        s = self._scale()
        ox, oy = self._origin()
        return int((pos.x() - ox) / s), int((pos.y() - oy) / s)

    # ---------- 交互 ----------

    def mousePressEvent(self, event) -> None:
        if event.button() != Qt.MouseButton.LeftButton:
            return
        x, y = self._to_logic(event.position())
        if self._show_lever():
            lv = self.layout_data.lever
            if (x - lv.x) ** 2 + (y - lv.y) ** 2 <= (lv.ring + 6) ** 2:
                self.sel_group, self.sel_index = GROUP_LEVER, 0
                self._drag = (GROUP_LEVER, 0)
                self.item_selected.emit(GROUP_LEVER, 0)
                self.update()
                return
        # 状态栏元素优先命中：先看最靠前的那个（wifi -> batt -> text）
        for idx in range(len(STATUS_KEYS) - 1, -1, -1):
            key = STATUS_KEYS[idx]
            sx, sy = self._status_pos().get(key)
            bx0, by0, bx1, by1 = self._status_box(key)
            if (sx + bx0 - 2 <= x <= sx + bx1 + 2
                    and sy + by0 - 2 <= y <= sy + by1 + 2):
                self.sel_group, self.sel_index = GROUP_STATUS, idx
                self._drag = (GROUP_STATUS, idx)
                self.item_selected.emit(GROUP_STATUS, idx)
                self.update()
                return

        ux, uy = self._to_unscaled(x, y)
        for group, idx, b in reversed(self._all_buttons()):
            hit_r = max(8, b.r + 6)
            if (ux - b.x) ** 2 + (uy - b.y) ** 2 <= hit_r ** 2:
                self.sel_group, self.sel_index = group, idx
                self._drag = (group, idx)
                self.item_selected.emit(group, idx)
                self.update()
                return

    def mouseMoveEvent(self, event) -> None:
        if self._drag is None:
            return
        x, y = self._to_logic(event.position())
        group, idx = self._drag
        if group == GROUP_STATUS:
            key = self._status_key_at(idx)
            sp = self._status_pos()
            sp.set(key, x, y)
            clamp_status(sp, key, self._lw, self._lh)   # 整体留在屏内
            nx, ny = sp.get(key)
            self.status_moved.emit(key, nx, ny)
            self.update()
            return
        if group == GROUP_LEVER:
            lv = self.layout_data.lever
            x, y = self._to_unscaled(x, y)
            margin = 2
            x = max(lv.ring + margin, min(self._lw - 1 - lv.ring - margin, x))
            low = max(lv.ring + margin, self._status_h + lv.ring)
            y = max(low, min(self._lh - 1 - lv.ring - margin, y))
            lv.x, lv.y = x, y
            self.lever_moved.emit(x, y)
            self.update()
            return
        items = self._group_items(group)
        if idx >= len(items):
            return
        b = items[idx]
        x, y = self._to_unscaled(x, y)
        x = max(b.r + 1, min(self._lw - 1 - b.r, x))
        low = max(b.r + 1, self._status_h + b.r)
        y = max(low, min(self._lh - 1 - b.r, y))
        b.x, b.y = x, y
        self.item_moved.emit(group, idx, x, y)
        self.update()

    def mouseReleaseEvent(self, event) -> None:
        self._drag = None

    def leaveEvent(self, event) -> None:
        self._drag = None

    # ---------- 渲染 ----------

    def paintEvent(self, event) -> None:
        s = self._scale()
        ox, oy = self._origin()
        painter = QPainter(self)
        painter.fillRect(self.rect(), QColor(10, 14, 20))
        painter.setRenderHint(QPainter.RenderHint.Antialiasing)

        content = QRectF(ox, oy, self._lw * s, self._lh * s)
        painter.fillRect(content, COL_BG)
        painter.setPen(QPen(QColor(49, 65, 91), 1))
        painter.drawRect(content)

        painter.save()
        painter.translate(ox, oy)
        painter.scale(s, s)

        if self._status_h > 0:
            painter.setPen(QPen(QColor(90, 70, 40), 1, Qt.PenStyle.DashLine))
            painter.drawLine(0, self._status_h, self._lw, self._status_h)

        self._draw_status(painter)

        k = self._hist_k()
        if k != 1.0:
            hcx, hcy = self._hist_center()
            painter.save()
            painter.translate(hcx, hcy)
            painter.scale(k, k)
            painter.translate(-hcx, -hcy)
        if self._show_lever():
            self._draw_lever(painter)
        for group, idx, b in self._all_buttons():
            self._draw_btn(painter, b)
            if group == self.sel_group and idx == self.sel_index:
                self._draw_highlight(painter, b)
        if self.sel_group == GROUP_LEVER and self.sel_index == 0:
            lv = self.layout_data.lever
            painter.setPen(QPen(QColor(255, 255, 255), 1, Qt.PenStyle.DashLine))
            painter.drawEllipse(lv.x - lv.ring - 2, lv.y - lv.ring - 2,
                                (lv.ring + 2) * 2, (lv.ring + 2) * 2)
        if k != 1.0:
            painter.restore()
        painter.restore()

    def _draw_status(self, painter: QPainter) -> None:
        """状态栏三件套的示意：虚线框 + 简短标签，可直接拖走。"""
        font = QFont("sans-serif", 5)
        painter.setFont(font)
        for idx, key in enumerate(STATUS_KEYS):
            sx, sy = self._status_pos().get(key)
            bx0, by0, bx1, by1 = self._status_box(key)
            bw, bh = bx1 - bx0, by1 - by0
            selected = self.sel_group == GROUP_STATUS and self.sel_index == idx
            painter.setPen(QPen(QColor(255, 255, 255) if selected else QColor(110, 100, 80),
                                1, Qt.PenStyle.DashLine))
            painter.drawRect(sx + bx0, sy + by0, bw, bh)
            painter.setPen(QPen(QColor(190, 200, 215), 1))
            if key == STATUS_WIFI:
                # 和固件一致：底部圆心一个点 + 往上三道弧
                painter.setBrush(QColor(190, 200, 215))
                painter.setPen(Qt.PenStyle.NoPen)
                painter.drawEllipse(sx - STATUS_WIFI_DOT_R, sy - STATUS_WIFI_DOT_R,
                                    STATUS_WIFI_DOT_R * 2, STATUS_WIFI_DOT_R * 2)
                painter.setBrush(Qt.BrushStyle.NoBrush)
                painter.setPen(QPen(QColor(190, 200, 215), 1))
                for r in STATUS_WIFI_ARCS:
                    painter.drawArc(sx - r, sy - r, r * 2, r * 2, 35 * 16, 110 * 16)
            elif key == STATUS_TEXT:
                painter.drawText(sx, sy, bw, bh,
                                 Qt.AlignmentFlag.AlignLeft | Qt.AlignmentFlag.AlignVCenter,
                                 "SOCD:UP DP:DIG MODE:XIN")
            else:
                painter.drawText(sx, sy, bw, bh,
                                 Qt.AlignmentFlag.AlignCenter, "电量")

    def _draw_highlight(self, painter: QPainter, b: Btn) -> None:
        painter.setPen(QPen(QColor(255, 255, 255), 1, Qt.PenStyle.DashLine))
        painter.drawEllipse(b.x - b.r - 3, b.y - b.r - 3, (b.r + 3) * 2, (b.r + 3) * 2)

    def _draw_btn(self, painter: QPainter, b: Btn) -> None:
        font = QFont("sans-serif", max(5, b.r - 2))
        painter.setFont(font)
        if b.square:
            size = b.r * 2
            x0, y0 = b.x - b.r, b.y - b.r
            painter.setPen(QPen(COL_RING, 1))
            painter.drawRect(x0, y0, size, size)
            painter.drawText(x0, y0, size, size,
                             Qt.AlignmentFlag.AlignCenter, b.label)
        else:
            painter.setPen(QPen(COL_RING, 1))
            painter.drawEllipse(b.x - b.r, b.y - b.r, b.r * 2, b.r * 2)
            painter.drawText(b.x - b.r, b.y - b.r, b.r * 2, b.r * 2,
                             Qt.AlignmentFlag.AlignCenter, b.label)

    def _draw_lever(self, painter: QPainter) -> None:
        lv = self.layout_data.lever
        painter.setPen(QPen(COL_RING, 1))
        painter.drawEllipse(lv.x - lv.ring, lv.y - lv.ring,
                            lv.ring * 2, lv.ring * 2)
        painter.setBrush(COL_KNOB)
        painter.setPen(Qt.PenStyle.NoPen)
        painter.drawEllipse(lv.x - lv.knob, lv.y - lv.knob,
                            lv.knob * 2, lv.knob * 2)
