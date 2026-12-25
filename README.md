<div align="center">

# 角笺 · CornerLeaf

**鼠标移到右下角，把便签带回桌面。移到右上角，留出整块屏幕。**

macOS · Objective-C / AppKit · 本地存储 · MIT

[源码](CornerLeaf-Publish) · [快速开始](#快速开始) · [使用指南](#使用指南) · [数据与备份](#数据与备份) · [参与开发](CornerLeaf-Publish/CONTRIBUTING.md)

<img src="CornerLeaf-Publish/icons.gif" width="640" alt="六款动态圆标，依次为电弧机甲、掌火人、发芽精灵、浮游水母、观星员、日月轨道">

</div>

## 桌面上只留正在做的事

开会时把议程钉在视频窗口旁边，点圆圈勾掉已讨论的事项。共享屏幕前，把鼠标移到右上角收起卡片。会后再移到右下角，接着写。

<p align="center"><img src="CornerLeaf-Publish/note.png" width="360" alt="桌面便签，包含可点击的圆形待办、字号、加粗、列表和置顶按钮"></p>

- **一张卡片，一组设置**。独立调整位置、大小、置顶状态和图标。选好后自动保存。
- **直接写，直接勾选**。支持字号、加粗、项目列表、编号和待办。可以粘贴截图，也可以输入常用 Markdown 标记。
- **从卡片直达正文**。单击左上角圆标，管理窗口会选中这张便签。左侧切换文件夹，中间按月份浏览，右侧直接编辑。

![角笺的三栏管理窗口，使用虚构便签演示搜索、文件夹、归档与编辑](CornerLeaf-Publish/library.png)

## 快速开始

首个公开源码版，目标系统为 macOS 13 及以上。已在 Apple 芯片、macOS 15.7 上编译测试。需要 Xcode Command Line Tools，无第三方运行时依赖。

首次使用开发工具可运行 `xcode-select --install`。安装完成后执行以下命令。

```sh
git clone https://github.com/zyd18671546350-dot/CornerLeaf.git
cd CornerLeaf/CornerLeaf-Publish
make run
```

也可以在 GitHub 选择 **Code → Download ZIP**，解压后进入 `CornerLeaf-Publish` 源码目录运行 `make run`。

首次启动后看屏幕顶部菜单栏的叠放卡片图标。应用不在程序坞显示。右键菜单栏图标可以新建便签或退出。需要长期使用时，退出后运行 `make install`，再从 `~/Applications/CornerLeaf.app` 启动。构建时只做本地临时签名，未经过 Apple 公证。

## 使用指南

| 操作 | 效果 |
| --- | --- |
| 鼠标停在右上角约 0.3 秒 | 临时收起所有桌面卡片 |
| 鼠标停在右下角约 0.3 秒 | 展开桌面卡片，重叠时自动排列 |
| 点击卡片的 × | 关闭这一张，触发角不会把它带回来 |
| 管理页 → 已关闭 → 在桌面打开 | 找回手动关闭的卡片 |
| 单击卡片圆标 | 打开管理页并定位当前便签 |
| 右键圆标 / ⌥ 单击圆标 | 选择图标 / 快速切换下一款 |
| ⌘ N / ⌘ B / ⌘ W | 新建 / 加粗 / 关闭当前窗口，需先聚焦角笺 |
| 列表中按回车 | 继续下一项，空项再按一次退出列表 |

**触发角冲突**　如果右下角同时弹出系统的快速备忘录，可在「系统设置 → 桌面与程序坞 → 触发角」调整冲突的动作。角笺不会修改系统设置。

**动态图标**　除上方六款，还有一棵飘雪圣诞树。使用 AppKit 路径绘制，遵循系统「减少动态效果」设置。仓库里的 GIF 仅用于展示。

## 数据与备份

正文保存在 `~/Library/Application Support/CornerLeaf/`。每张卡片同时保存纯文本和带格式的 RTFD 数据，后者以 `.rich` 结尾，包含粘贴的图片。应用优先加载富文本。文件夹、位置、图标等偏好使用 `org.cornerleaf.desktop` 域。

备份前退出角笺，将以下两个命令的输出放在同一个安全位置。请为每次备份使用新目录。

```sh
backup=$(mktemp -d "$HOME/CornerLeaf-backup.XXXXXX")
ditto "$HOME/Library/Application Support/CornerLeaf" "$backup/Notes"
defaults export org.cornerleaf.desktop "$backup/Preferences.plist"
echo "$backup"
```

本地文件未做应用层加密，不提供云同步。卸载时退出后移走应用即可，便签数据会保留。

## 开发与反馈

- `make test` 在独立临时目录运行界面测试，需要已登录的 Mac 图形桌面。
- [贡献指南](CornerLeaf-Publish/CONTRIBUTING.md) 列出了源码入口、验证步骤和演示图生成方法。
- [问题反馈](https://github.com/zyd18671546350-dot/CornerLeaf/issues) 请附系统版本、复现步骤和脱敏截图。

本项目采用 [MIT 许可证](CornerLeaf-Publish/LICENSE)。项目文档的组织参考了 [Maccy](https://github.com/p0deje/Maccy)，图标绘制参考了 [Lucide](https://github.com/lucide-icons/lucide) 的小尺寸线条风格。
