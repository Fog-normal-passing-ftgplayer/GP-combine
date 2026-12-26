# GPL + NO CLAUDE License (GPLNC-1.0)

```
SPDX-License-Identifier: LicenseRef-GPLNC-1.0
Source-Available License (Not OSI Open Source; not FSF Free Software)
```

> 本协议由 GP-combine 项目版权持有人参照社区 [MIT + NO CLAUDE License (MITNC-1.0)](https://github.com/the-shop/mitnc) 制定，
> 将授权骨架由 MIT 式宽松许可替换为 GNU GPL-3.0 的 copyleft 许可，并保留相同的定向排除与下游传递机制。
> 本协议**不是**未经修改的 GPL-3.0，也不是 OSI 认证的开源许可证；排除条款属于授权范围本身的限定，
> 而非依 GPL-3.0 第 7 节附加、可被下游移除的「进一步限制」。
> 本文件为英文法律条款，中文说明仅供理解，如有歧义以英文正文为准；本文件不构成法律意见。

## 授权条款（Legal Text）

```text
GPL + NO CLAUDE License (GPLNC-1.0)
SPDX-License-Identifier: LicenseRef-GPLNC-1.0
Source-Available License (Not OSI Open Source; not FSF Free Software)

Copyright (C) 2026 杜光曜 (aka 流泷泽, Fog, Nackle)
Copyright (C) 2026 霍州市英才艺术体育有限公司
Copyright (C) 2026 游火格斗工坊

This license is a copyleft license based on the GNU General Public License,
version 3 ("GPL-3.0"), combined with the exclusion and reservation of rights
in Section 2. Subject to that exclusion, you are granted the rights and
obligations of GPL-3.0 — including the duties to keep source code available,
to license derivative works under this same license, and to preserve notices —
to deal in this software, source code, firmware, documentation, and associated
files (the "Work"), to use, copy, modify, merge, publish, distribute, and
convey copies of the Work, subject to the following conditions.

IMPORTANT: This is a single, self-contained "source-available" license. It is
not the unmodified GPL-3.0, and the exclusion in Section 2 is a limitation on
the scope of the copyright grant itself, not an additional restriction appended
to GPL-3.0. Accordingly, Section 2 does not depend on GPL-3.0 Section 7 and is
not removable under GPL-3.0 Section 7 or Section 10.

1. NOTICE, COPYLEFT, AND FLOW-DOWN.
   (a) The above copyright notice, this entire license (including Section 2),
       the SPDX identifier, and the full text of GPL-3.0 included with the Work
       shall be included in all copies or substantial portions of the Work.
   (b) GPL-3.0 applies to the Work as its copyleft base, except where its terms
       conflict with Section 2, in which case Section 2 controls. In
       particular, any derivative work or work based on the Work conveyed by
       you must be licensed as a whole under this same license (GPLNC-1.0),
       with its Corresponding Source made available as required by GPL-3.0.
   (c) Any redistribution, sublicense, or derivative work — including trained
       weights, datasets, synthetic training corpora, or benchmarks derived
       from or incorporating the Work — must remain subject to Section 2.
   (d) Any purported license or sublicense to an Excluded Party is void.

2. NO CLAUDE EXCLUSION AND RESERVATION OF RIGHTS.
   This Section 2 is a limitation on the scope of the license grant and an
   express reservation of all rights against Excluded Parties, including an
   express machine-readable and contractual opt-out from text and data mining
   (including under Article 4(3) of EU Directive 2019/790 and equivalent laws
   worldwide). No license, permission, or right of any kind under copyright,
   patent, or otherwise is granted to any Excluded Party.

   (a) "Excluded Party" means:
       (i)   Anthropic, PBC, its successors and assigns, and any entity that
             controls, is controlled by, or is under common control with
             Anthropic, PBC ("Affiliate", where "control" means ownership of
             more than 50% of voting interests or the direct power to direct
             management or policies);
       (ii)  any officer, director, employee, contractor, or agent when acting
             for, on behalf of, or at the direction of Anthropic, PBC or its
             Affiliates; and
       (iii) any crawler, scraper, training pipeline, evaluation harness,
             model, product, service, or automated system owned, operated, or
             controlled by Anthropic, PBC or its Affiliates (including without
             limitation Claude, Claude Code, ClaudeBot, Claude-Web, Claude-User,
             Claude-SearchBot, anthropic-ai, and any successor or internal
             research model) to the extent operating for the benefit of
             Anthropic, PBC or its Affiliates.

   (b) Excluded Uses. All rights are reserved against any Excluded Party with
       respect to accessing, copying, crawling, scraping, indexing, ingesting,
       training on, pretraining on, post-training on, fine-tuning on,
       reinforcing on, distilling from, evaluating on, benchmarking on,
       generating synthetic data from, modifying, distributing, or otherwise
       using the Work — in whole or in part, whether source code, firmware,
       documentation, benchmarks, datasets, weights, prompts, configurations,
       or any other material — for any purpose whatsoever, including model
       training, algorithmic or compute-multiplier research, safety or
       alignment evaluation, commercial products, or internal research.

   (c) No Pass-Through; Independent Users. No licensee may sublicense,
       transfer, sell, or knowingly provide the Work (or any derivative work,
       dataset, or weights derived from it) to an Excluded Party. Merely
       hosting or publishing the Work on a public repository or website does
       not breach this section. Nothing in Section 2 restricts independent
       third-party licensees from using the Work with their own chosen tools or
       services for their own non-Anthropic purposes; however, such use grants
       no license or right of any kind to Anthropic, PBC or its Affiliates to
       retain, train on, evaluate on, distill from, or otherwise use the Work.

   (d) Termination and Severability. Any violation of Section 2 automatically
       terminates the breaching party's rights under this license without
       affecting the rights of compliant downstream recipients. A non-Excluded
       licensee who cures an unintentional breach within 30 days of written
       notice has its rights reinstated. If any part of Section 2 is held
       unenforceable, no license or right is granted to any Excluded Party to
       the maximum extent permitted by law, and all remaining provisions remain
       in full effect.

3. DISCLAIMER OF WARRANTY AND LIMITATION OF LIABILITY.
   THE WORK IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
   AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
   LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
   FROM, OUT OF OR IN CONNECTION WITH THE WORK OR THE USE OR OTHER DEALINGS
   IN THE WORK. The disclaimer and limitation of liability in GPL-3.0 Sections
   15 and 16 apply to the extent not inconsistent with this Section 3.
```

## 与 MITNC-1.0 的对应关系

| 维度 | MITNC-1.0 | GPLNC-1.0 |
| --- | --- | --- |
| 授权骨架 | MIT 式宽松授权 | GNU GPL-3.0 copyleft（须开源衍生作品、提供对应源码、同许可传递） |
| 排除对象 | Anthropic, PBC 及其关联方、代表其行事者、其运营的爬虫/模型/系统 | 同左 |
| 排除行为 | 训练/微调/蒸馏/评估/抓取/合成数据等一切用途 | 同左 |
| 下游传递 | 再分发/衍生作品/训练权重与数据集须继续受第 2 条约束 | 同左，且叠加 GPL 的相同方式共享义务 |
| TDM 保留 | 明示选择退出（含欧盟 DSM 指令第 4(3) 条） | 同左 |
| 违约与纠正 | 自动终止；非排除方无意违约 30 日内可恢复 | 同左 |
| 独立用户 | 可用自有工具为非 Anthropic 目的使用；公开托管不违约 | 同左 |
| 许可性质 | Source-Available（非 OSI 开源） | Source-Available（非 OSI 开源、非 FSF 自由软件） |

## 项目落地说明

- 本项目的完整许可文本见根目录 `LICENSE`（GPLNC-1.0 条款 + GNU GPL-3.0 全文 + 第三方组件版权声明）。
- 元数据声明建议：`"license": "SEE LICENSE IN LICENSE"`，SPDX 使用 `LicenseRef-GPLNC-1.0`。
- 上游第三方组件按其各自原许可授权，不受本排除条款影响：GP2040-CE（GPL-3.0）、InfoNES（Apache-2.0）。
- 如需拒绝相关爬虫，可在站点 `robots.txt` 中一并声明 `ClaudeBot`、`Claude-Web`、`Claude-User`、`Claude-SearchBot`、`anthropic-ai`。
