# :hammer_and_wrench:VS Code 多文件项目编译链接
---

## :dart:最初问题
最初 `tasks.json` 文件中使用的全部是绝对路径，因为使用相对路径老是编译错误，当时急着完成项目就先无脑使用绝对路径了。

---
## :key:解决过程
将 `"command": "g++.exe",` 改为现在使用的相对路径，`"g++.exe"` 已经加入了系统环境变量，使用相对路径时，命令行会到环境变量 `PATH` 中找 `g++.exe` 的路径。


将几个 `.cpp` 文件放进 `src/` 文件夹，然后将 `"args":` 中的参数改为 `src/*.cpp` ，只不过在 win11 的 cmd 中好像不支持通配符的使用，就改为一个个罗列了。


链接出的目标文件，即 `"-o",` 参数后的 `"Sokoban.exe"` 文件没有加路径，默认放在当前工作目录，即后面的 `cwd` (Current Wording Directory)。


将所有 `.h` 头文件放到 `include/` 文件夹下。这时就要加上链接用到的参数 `"-I",`，后面带上 `include` 目录名。在编译预处理阶段，预处理器会根据各个 `.cpp` 文件开始处的 `#include` 预处理指令前往 `include/` 文件夹下找到各个头文件，并将其代码原封不动地粘贴到 `.cpp` 文件中。各个头文件开头的 `#pragma once` 保证了各个头文件只会被包含一次，防止重复声明。


最后的几个 `"-l"` 开头的参数是链接库。这里不细说，详见后面的拓展延伸部分。


将 `"cwd"` 的值由 `"${fileDirname}"` 改为 `"${workspaceFolder}"`，`"${fileDirname}"` 代表当前打开文件所在的文件夹，而 `"${workspaceFolder}"` 代表 VS Code 中打开的文件夹。如果不改，在不同的文件中按 `Ctrl` + `Shift` + `B` 对应的文件夹就不同，会导致编译失败。比如如果直接在 `tasks.json` 文件夹中操作，`"cwd"` 就是 `.vscode` 文件夹，前面所有的 `src/*.cpp` 和 `include/*.h` 就都找不到。

---
## :bulb:拓展延伸

按 `Ctrl` + `Shift` + `B` 后其实是 VS Code 在自动执行 `tasks.json` 中的配置。所以直接在 cmd 命令行手动输入相应指令也是完全一样的。
`"command": "g++.exe",` 调用 `g++` 的指令。
`args` 中的内容含义：
|值|意义|
|:---|:---|
|`"-fdiagnostics-color=always"`|编译报错颜色|
|`"-g"`|生成调试信息|
|`"src/*.cpp"`|目录/源文件（这里的 `*` 只是省略写法，实际是要全列出来的）|
|`"-o"`|指定编译链接出的目标文件路径和文件名|
|`"Sokoban.exe"` 或 `"build/Sokoban.exe"`|编译链接出的目标文件路径和文件名|
|`"-I"`|指定包含头文件的路径|
|`"include"`|需要包含的头文件的路径|
|`"-leasyx"`|链接 EasyX 图形库|
|`"-lgdi32"` 和 `"-lole32"`|链接 Windows 系统底层图形和 COM 组件库（EasyX 的依赖）|

以上命令等价于在项目根目录中命令行输入：
```cmd
g++ src/main.cpp src/Map.cpp src/Player.cpp src/LevelManager.cpp src/GameEngine.cpp -o build/Sokoban.exe -I include -leasyx -lgdi32 -lole32
```
这里省去了控制报错和调试的内容，因为它们不影响最终可执行程序的生成。
:point_right: 值得注意的是，经过实际操作发现，这段代码中 `/` 和 `\` 是可以混用的。

后续运行时，如果直接在 `build/` 文件夹下找 `Sokoban.exe` 并双击运行，是无法正常运行的，因为此时工作目录是 `build\` 而非 `Sokoban\build\`，而 `Sokoban.exe` 在运行时会到当前工作目录下去找外部依赖文件 `levels.txt`，那么运行后就会发现无法加载地图，因为找不到 `levels.txt`。
此时有三种解决方法：
1. 直接复制一份 `levels.txt` 到 `build\` 中，简单粗暴。
2. 把`LevelManager.cpp` 中加载 `levels.txt` 的路径由 `"levels.txt"` 换成 `"../level.txt"`。
3. 每次运行 `Sokoban.exe` 时，确保当前工作目录是 `Sokoban\` 而非 `Sokoban\build\`，这样就只能在命令行中运行，而不能靠鼠标点击运行。每次运行时在 `Sokoban\` 下输入：
   ```cmd
   build\Sokoban.exe
   ```
   即可，这样工作目录就是 `Sokoban\`。
   :point_right: 注意，这里必须使用 `\`。

当前采用的是第二种方法。

---
Lchao @ 2026.6.20