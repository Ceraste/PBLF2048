# PBLF2048

一个使用 C++ 与 EasyX 编写的 Windows 桌面版 2048 小游戏项目。

## 文档导航

- [中文详细说明](./README_CN.md)
- [English README](./README_EN.md)
- [项目目录说明](./PBLF2048/README.md)

## 项目亮点

- 支持 `4x4` 和 `5x5` 两种棋盘模式
- 支持键盘操作与鼠标点击按钮交互
- 包含分数、最高分、步数、暂停状态与历史记录显示
- 提供 Visual Studio 工程文件与 Makefile

## 仓库结构

```text
.
+-- PBLF2048.sln
+-- README.md
+-- README_CN.md
+-- README_EN.md
+-- .gitignore
`-- PBLF2048/
    +-- assets/
    +-- include/
    +-- src/
    +-- Makefile
    +-- PBLF2048.vcxproj
    `-- README.md
```

## 构建方式

1. 用 Visual Studio 打开 `PBLF2048.sln`。
2. 选择 `Release|x86` 或 `Release|x64`。
3. 编译后可执行文件会输出到 `PBLF2048/build/` 下。

GitHub 仓库首页只会自动渲染根目录的 `README.md`，所以这里作为默认入口页，详细中英文说明分别放在上面的文档中。
