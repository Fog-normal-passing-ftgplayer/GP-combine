"""轻量追踪日志：把预览启动/重编译/选库的关键决策写进文件。

路径：~/.config/gpfusion/trace.log（Windows: %APPDATA%/gpfusion/trace.log）。
同时打到 stderr，方便从终端启动时直接看。
"""
from __future__ import annotations

import os
import sys
import threading
import time
from pathlib import Path

_LOCK = threading.Lock()
_PATH: Path | None = None


def trace_path() -> Path:
    global _PATH
    if _PATH is None:
        if os.name == "nt":
            base = Path(os.environ.get("APPDATA", str(Path.home()))) / "gpfusion"
        else:
            base = Path(os.environ.get("XDG_CONFIG_HOME", str(Path.home() / ".config"))) / "gpfusion"
        base.mkdir(parents=True, exist_ok=True)
        _PATH = base / "trace.log"
    return _PATH


def tr(*parts: object) -> None:
    line = "[%s] %s" % (time.strftime("%H:%M:%S"), " ".join(str(p) for p in parts))
    try:
        with _LOCK:
            with open(trace_path(), "a", encoding="utf-8") as f:
                f.write(line + "\n")
    except Exception:  # noqa: BLE001
        pass
    try:
        sys.stderr.write(line + "\n")
    except Exception:  # noqa: BLE001
        pass


def reset(path: Path | None = None) -> None:
    """测试用：换日志路径 / 清空。"""
    global _PATH
    if path is None:
        try:
            trace_path().unlink(missing_ok=True)
        except Exception:  # noqa: BLE001
            pass
    else:
        _PATH = path
