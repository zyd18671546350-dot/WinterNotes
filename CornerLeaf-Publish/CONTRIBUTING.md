# 参与 WinterNotes 开发

先用一张空便签复现问题。提交前检查截图、日志与测试数据，避免把私人笔记、账号或本机路径带入仓库。

## 代码地图

| 文件 | 负责内容 |
| --- | --- |
| CornerLeaf.m | 应用入口、卡片窗口、菜单栏、本地保存 |
| Library.inc | 文件夹、搜索、归档、三栏管理窗口 |
| Editor.inc、Controls.inc、Typography.inc | 富文本、字号、Markdown、勾选与列表 |
| Corners.inc | 多屏坐标、停留时间、卡片排列 |
| Drawing.inc、Designs.inc、Picker.inc、Motion.inc | 绘制、图标选择与动画 |
| Tests.inc、Showcase.inc | 隔离测试、演示数据与图片生成 |

项目以一个 Objective-C 编译单元构建。各 .inc 文件由主文件按依赖顺序引入，无需单独编译。

## 验证改动

1. 在 macOS 图形桌面执行 `make clean && make test`。测试会短暂显示测试窗口，终端输出临时目录。
2. 用 `make run` 检查窄卡片、管理窗口和多屏触发角。确认手动关闭的便签不会随触发角展开。
3. 修改存储或编辑器时，测试中文输入、粘贴图片、富文本重启恢复和撤销。修改动画时也要验证减少动态效果。
4. 提交一个主题明确的拉取请求，写清改动目的、验证环境与尚未验证的情况。

## 更新演示素材

运行 `CORNERLEAF_PREVIEW=1 make test`，在输出的临时目录中找到 note.png、library.png 和 frame00.png 至 frame59.png。请检查图片只含演示文字。可选用 FFmpeg 生成动图，在临时目录执行以下命令。

```sh
ffmpeg -framerate 15 -i frame%02d.png -vf 'scale=900:-1:flags=lanczos,split[a][b];[a]palettegen[p];[b][p]paletteuse=dither=bayer' -loop 0 icons.gif
```

只将最终两张 PNG 和一个 GIF 放回项目根目录。不要上传整个临时目录。
