# 🚀 Инструкция по загрузке Dungeon Pixels на GitHub

## Шаг 1: Создать репозиторий на GitHub

1. **Откройте браузер** и перейдите: https://github.com/new
2. **Заполните форму:**
   - **Repository name:** `dungeon-pixels`
   - **Description:** `Complete retro RPG game built with C++ and SDL2`
   - **Visibility:** Выберите `Public`
   - **⚠️ ВАЖНО:** НЕ СТАВЬТЕ галочки на:
     - ❌ "Add a README file"
     - ❌ "Add .gitignore" 
     - ❌ "Choose a license"
3. **Нажмите:** `Create repository`

## Шаг 2: Загрузить проект

После создания репозитория GitHub покажет инструкции. Выберите раздел:
**"…or push an existing repository from the command line"**

Выполните команды в PowerShell/командной строке:

```bash
git remote add origin https://github.com/DawwwidShapiro/dungeon-pixels.git
git branch -M main
git push -u origin main
```

## Шаг 3: Альтернативный способ (через GitHub Desktop)

Если командная строка не работает:

1. **Скачайте GitHub Desktop:** https://desktop.github.com/
2. **Установите и войдите** в свой аккаунт GitHub
3. **File → Add Local Repository**
4. **Выберите папку:** `C:\Work\QoderProject\Dungeon Pixels`
5. **Publish repository** на GitHub

## Шаг 4: Проверить результат

После успешной загрузки ваш репозиторий будет доступен:
**https://github.com/DawwwidShapiro/dungeon-pixels**

### ✅ Что будет загружено:

- 🎮 **Готовая игра:** `build_new/Release/DungeonPixels.exe`
- 📦 **Все DLL библиотеки** для запуска
- 💾 **Полный исходный код:** `src/main.cpp`
- 📋 **Документация:** README файлы
- 🛠️ **Скрипты сборки:** CMakeLists.txt
- 🚀 **Быстрый запуск:** `run_game.bat`

### 🎯 Игроки смогут:

1. Скачать Release версию
2. Запустить `run_game.bat`
3. Играть сразу без установки!

---

## 🔧 Решение проблем

### Проблема: "Authentication failed"
**Решение:** Настройте Git credentials:
```bash
git config --global user.name "Ваше имя"
git config --global user.email "ваш@email.com"
```

### Проблема: "Repository not found" 
**Решение:** Убедитесь, что репозиторий создан на GitHub

### Проблема: "Permission denied"
**Решение:** Используйте GitHub Desktop или Personal Access Token

---

**Готово! Ваша игра будет доступна всему миру! 🌍🎮**