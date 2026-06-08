CC = cl
CFLAGS = /EHsc /Iinclude
LFLAGS = user32.lib gdi32.lib winmm.lib shell32.lib

EASYX_LIB ?= "F:\VisualStudio\Product\VC\Auxiliary\VS\lib\x86\EasyXa.lib"
TARGET = build\bin\PBLF.exe

SRCS = src\CoreAchieve.cpp src\CoreDataGenerate.cpp src\GameControl.cpp src\GameStateManage.cpp src\global.cpp src\Lists.cpp src\main.cpp src\Title.cpp
OBJS = $(SRCS:.cpp=.obj)

all: $(TARGET)

$(TARGET): $(OBJS)
	if not exist build\bin mkdir build\bin
	$(CC) $(OBJS) $(LFLAGS) $(EASYX_LIB) /link /SUBSYSTEM:WINDOWS /OUT:$(TARGET)

.cpp.obj:
	$(CC) $(CFLAGS) /c $< /Fo$@

clean:
	del /Q src\*.obj $(TARGET) 2>NUL
