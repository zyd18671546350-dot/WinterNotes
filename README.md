# WinterNotes

把待办贴在 Mac 的屏幕边上。**右上角收起，右下角展开。**

WinterNotes 是一款用 AppKit 写的 macOS 桌面便签。每张便签都能单独置顶，文字和图片保存在本机。无需注册账号。

[安装](#安装) · [快捷操作](#快捷操作) · [数据与备份](#数据与备份) · [查看源码](CornerLeaf-Publish)

<p align="center"><img src="desktop-card.png" width="353" alt="WinterNotes 实际桌面卡片，带有飘雪圣诞树、待办圆圈和置顶按钮"></p>

## 收起、关闭，还是归档？

比如你正对着一张清单检查周末要带的东西。相机装好了，点一下前面的圆圈。要切到地图看路线，就把鼠标移到屏幕右上角。看完再移到右下角，清单还在，刚才打的勾也还在。

| 想做什么 | 怎么操作 | 下次移到右下角 |
| --- | --- | --- |
| 暂时腾出桌面 | 在右上角停留约 0.3 秒 | 收起的卡片一起回来 |
| 这张先不看了 | 点卡片右上角的 × | 留在「已关闭」里 |
| 事情办完了，留个记录 | 在管理窗口点归档 | 留在「已归档」里 |

## 从一张卡片找到所有便签

单击卡片左上角的圆形图标，管理窗口会直接选中这张便签。左边切换文件夹，中间按月份翻看，右边编辑全文。记不住标题时，在搜索框里输入正文中的几个字就能找回。

在「已关闭」或「已归档」里选中便签，点右上角的「在桌面打开」或「恢复到桌面」，它就会重新出现在桌面上。

## 给每张卡片选个图标

右键单击圆形图标查看可选样式，或按住 **⌥ Option** 单击，直接换到下一款。图标按便签单独保存，系统开启「减少动态效果」时会停止播放。

<img src="CornerLeaf-Publish/icons.gif" width="640" alt="六款动态图标，从左到右为电弧机甲、掌火人、发芽精灵、浮游水母、观星员和日月轨道">

## 安装

目前提供源码安装，目标系统为 macOS 13 及以上。已在 Apple 芯片的 macOS 15.7 上测试。编译需要 Xcode 命令行工具，尚未安装时先运行 `xcode-select --install`。

```sh
git clone https://github.com/zyd18671546350-dot/WinterNotes.git
cd WinterNotes/CornerLeaf-Publish
make run
```

也可以在 GitHub 选择 **Code → Download ZIP**，解压后进入 `CornerLeaf-Publish` 源码目录运行 `make run`。

**启动后去菜单栏找叠放卡片图标。** WinterNotes 不在程序坞显示。单击菜单栏图标打开管理窗口，右键可以新建便签、收起卡片或退出。

要把应用放进个人应用程序目录，先退出 WinterNotes，再运行 `make install`。以后可直接打开 `~/Applications/WinterNotes.app`。本地构建使用临时签名，未经过 Apple 公证。

## 快捷操作

| 操作 | 用途 |
| --- | --- |
| 点击图钉 | 在其他窗口上方保留当前卡片，再点一次取消 |
| 点击字号数字 | 调整所选文字或接下来输入的字号 |
| ⌘ N / ⌘ B / ⌘ W | 在 WinterNotes 中新增便签、切换加粗或关闭当前窗口 |
| ⌘ V | 将剪贴板里的文字或截图贴进便签 |
| 列表中按回车 | 继续下一项，在空项再按一次退出列表 |

如果右下角同时弹出「快速备忘录」，可前往「系统设置 → 桌面与程序坞 → 触发角」调整。WinterNotes 不会自行更改系统设置。

## 数据与备份

为兼容旧版，正文仍保存在 `~/Library/Application Support/CornerLeaf/`。每张卡片同时保存纯文本和带格式的 RTFD 数据，后者以 `.rich` 结尾，包含粘贴的图片。应用优先加载富文本。文件夹、位置、图标等偏好使用 `org.cornerleaf.desktop` 域。

备份前退出 WinterNotes，将以下两个命令的输出放在同一个安全位置。请为每次备份使用新目录。

```sh
backup=$(mktemp -d "$HOME/WinterNotes-backup.XXXXXX")
ditto "$HOME/Library/Application Support/CornerLeaf" "$backup/Notes"
defaults export org.cornerleaf.desktop "$backup/Preferences.plist"
echo "$backup"
```

本地文件未做应用层加密，不提供云同步。卸载时退出后移走应用即可，便签数据会保留。

## 开发与反馈

- `make test` 在独立临时目录运行界面测试，需要已登录的 Mac 图形桌面。
- [贡献指南](CornerLeaf-Publish/CONTRIBUTING.md) 列出了源码入口、验证步骤和演示图生成方法。
- [问题反馈](https://github.com/zyd18671546350-dot/WinterNotes/issues) 请附系统版本、复现步骤和脱敏截图。

本项目采用 [MIT 许可证](CornerLeaf-Publish/LICENSE)。项目文档的组织参考了 [Maccy](https://github.com/p0deje/Maccy)，图标绘制参考了 [Lucide](https://github.com/lucide-icons/lucide) 的小尺寸线条风格。
