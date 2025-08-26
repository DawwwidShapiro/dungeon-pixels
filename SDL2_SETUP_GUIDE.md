# Пошаговая установка SDL2 для Dungeon Pixels

## Способ 1: Упрощенная установка через vcpkg

### Шаг 1: Скачайте и установите vcpkg
```cmd
# Откройте командную строку как администратор
cd C:\
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
```

### Шаг 2: Установите SDL2 пакеты
```cmd
.\vcpkg.exe install sdl2:x64-windows
.\vcpkg.exe install sdl2-image:x64-windows
.\vcpkg.exe install sdl2-ttf:x64-windows
.\vcpkg.exe install sdl2-mixer:x64-windows
```

### Шаг 3: Интегрируйте с Visual Studio
```cmd
.\vcpkg.exe integrate install
```

## Способ 2: Ручная установка SDL2

### Шаг 1: Скачайте SDL2 библиотеки
1. Перейдите на https://www.libsdl.org/download-2.0.php
2. Скачайте "SDL2-devel-2.28.5-VC.zip"
3. Скачайте "SDL2_image-devel-2.6.3-VC.zip" 
4. Скачайте "SDL2_ttf-devel-2.0.15-VC.zip"
5. Скачайте "SDL2_mixer-devel-2.0.4-VC.zip"

### Шаг 2: Распакуйте в C:\SDL2\
```
C:\SDL2\
├── SDL2-2.28.5\
├── SDL2_image-2.6.3\  
├── SDL2_ttf-2.0.15\
└── SDL2_mixer-2.0.4\
```

### Шаг 3: Добавьте в PATH
Добавьте в переменную PATH:
- C:\SDL2\SDL2-2.28.5\lib\x64
- C:\SDL2\SDL2_image-2.6.3\lib\x64
- C:\SDL2\SDL2_ttf-2.0.15\lib\x64
- C:\SDL2\SDL2_mixer-2.0.4\lib\x64

## Сборка игры после установки SDL2

### С vcpkg:
```cmd
cd "C:\Work\QoderProject\Dungeon Pixels"
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Release
```

### С ручной установкой:
```cmd
cd "C:\Work\QoderProject\Dungeon Pixels"
mkdir build && cd build
set SDL2_DIR=C:/SDL2/SDL2-2.28.5
cmake ..
cmake --build . --config Release
```

## Запуск игры
```cmd
cd Release
.\DungeonPixels.exe
```

## Управление:
- WASD/Стрелки - Движение
- Space - Атака мечом
- I/Tab - Инвентарь
- ESC - Меню

## Устранение проблем

### Проблема: "SDL2 not found"
- Убедитесь, что vcpkg интегрирован: `vcpkg integrate install`
- Или укажите путь к SDL2 вручную: `set SDL2_DIR=C:/path/to/SDL2`

### Проблема: "Missing DLL"
- Скопируйте SDL2.dll, SDL2_image.dll и др. в папку с .exe
- Или добавьте bin папки SDL2 в PATH

### Проблема: "vcpkg not found"
- Убедитесь, что вы в правильной папке: `cd C:\vcpkg`
- Запустите bootstrap еще раз: `.\bootstrap-vcpkg.bat`