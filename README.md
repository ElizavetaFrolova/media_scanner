# Media Scanner

Приложение на C++ под Linux, которое через равные интервалы времени обходит домашний каталог пользователя, находит мультимедийные файлы и формирует файл `.media_files` в домашнем каталоге в формате JSON.

Программа ищет файлы следующих типов:

- аудио;
- видео;
- изображения.

Результат сохраняется в файл:

```text
~/.media_files
````

## Сборка проекта

Склонируйте репозиторий:

```bash
git clone https://github.com/ElizavetaFrolova/media_scanner
cd media_scanner
```

Загрузите submodule с GoogleTest:

```bash
git submodule update --init --recursive
```

Или сразу склонируйте репозиторий вместе с submodule:

```bash
git clone --recurse-submodules https://github.com/ElizavetaFrolova/media_scanner
cd media_scanner
```

Соберите проект из корня:

```bash
cmake -S . -B build
cmake --build build
```

Полная пересборка:

```bash
rm -rf build
cmake -S . -B build
cmake --build build
```

## Запуск программы

Запуск с интервалом по умолчанию:

```bash
./build/media_scanner
```

По умолчанию домашний каталог сканируется каждые 60 секунд.

Запуск с указанием интервала сканирования в секундах:

```bash
./build/media_scanner 10
```

В этом примере домашний каталог будет сканироваться каждые 10 секунд.

Остановить программу можно сочетанием клавиш:

```text
Ctrl+C
```

После запуска программа создаёт или обновляет файл:

```text
~/.media_files
```

## Запуск тестов

Запуск тестов напрямую:

```bash
./build/tests/media_scanner_tests
```

Также можно запустить тесты через CTest:

```bash
ctest --test-dir build --output-on-failure
```


