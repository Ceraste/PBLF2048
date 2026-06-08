# PBLF2048

一个使用 C++ 与 EasyX 编写的 Windows 桌面版 2048 小游戏项目。

[English README](E:/Users/PBLF2048/README.md)

## 仓库结构

```text
.
+-- PBLF2048.sln
+-- README.md
+-- README_CN.md
+-- .gitignore
`-- PBLF2048/
    +-- assets/
    |   `-- images/
    +-- build/
    +-- include/
    +-- src/
    +-- Makefile
    +-- PBLF2048.vcxproj
    +-- PBLF2048.vcxproj.filters
    `-- README.md
```

## 项目特点

- 支持 `4x4` 与 `5x5` 两种棋盘模式
- 支持键盘控制与鼠标点击按钮交互
- 支持分数、最高分、步数、暂停状态与历史记录显示
- 提供 Visual Studio 工程文件与解决方案文件

## 目录说明

- `PBLF2048/src/`
  存放项目源码。
- `PBLF2048/include/`
  存放头文件。
- `PBLF2048/assets/images/`
  存放项目保留的图片资源。
- `PBLF2048/build/`
  存放构建产物、中间文件和运行时数据。

## 构建方式

### Visual Studio

1. 打开 `PBLF2048.sln`。
2. 选择 `Release|x86` 或 `Release|x64`。
3. 编译项目。

编译完成后的可执行文件输出到：

- `PBLF2048/build/win32/Release/`
- `PBLF2048/build/x64/Release/`

### Makefile

项目附带了一个 `Makefile`，可在已经配置好 MSVC 编译环境的命令行中使用。

如果你的 EasyX 库路径不同，可以覆盖 `EASYX_LIB` 变量。

示例：

```powershell
mingw32-make EASYX_LIB="F:\VisualStudio\Product\VC\Auxiliary\VS\lib\x86\EasyXa.lib"
```

Makefile 构建输出路径为：

```text
PBLF2048/build/bin/PBLF.exe
```

## 运行说明

编译完成后，直接运行生成的 `PBLF.exe` 即可。

游戏运行时会把历史记录写入：

```text
PBLF2048/build/data/gameinfo.txt
```

## 操作方式

- `W / A / S / D`
  移动方块
- `方向键`
  移动方块
- `R`
  重新开始
- `P`
  暂停或继续
- `H`
  查看历史记录
- `K`
  重新选择棋盘大小
- `Q` 或 `Esc`
  退出游戏
- 鼠标
  点击界面按钮进行操作

## 补充说明

- 仓库已经通过 `.gitignore` 忽略了 Visual Studio 缓存、编译产物和调试文件。
- 当前版本的界面主要使用 EasyX 直接绘制，`assets/images/` 中的图片资源被保留下来，便于后续继续扩展或回退旧方案。
- 更详细的项目内说明可以查看 [PBLF2048/README.md](E:/Users/PBLF2048/PBLF2048/README.md)。
