# Silent Storm Remaster

Русский · [English](README.en.md)

Современный движок для **Silent Storm 1.2** на основе [Silent Storm Reconstruction](https://github.com/met-nikita/Silent-Storm-Reconstruction) и [исходников Nival](https://github.com/nival/Silent-Storm).

## Запуск и установка

1. Понадобится купленная **Silent Storm Gold Edition** в Steam или GOG и данные основной игры версии **1.2**.
2. Скачайте лаунчер для своей системы, распакуйте архив и запустите приложение. [Windows x64](https://github.com/mrartanis/silent-storm-remaster/releases/latest/download/silent-storm-launcher-windows-x64.zip) · [Linux x64](https://github.com/mrartanis/silent-storm-remaster/releases/latest/download/silent-storm-launcher-linux-x64.tar.gz) · [macOS ARM64](https://github.com/mrartanis/silent-storm-remaster/releases/latest/download/silent-storm-launcher-macos-arm64.zip)
3. Укажите папку основной Silent Storm или нажмите **Импорт из GOG…** и выберите полный офлайн-установщик `setup_….exe`, оставив все его `.bin` рядом. Распаковщик уже входит в лаунчер — устанавливать его отдельно не нужно.
4. Скачайте движок и, если хотите, HD-пак прямо в лаунчере. Он сам установит всё необходимое.
5. Нажмите **Играть**. Вы великолепны.

## Возможности

- 64-битный движок для Windows, Linux, macOS и Android с поддержкой оригинальных игровых данных.
- Широкоформатный режим, масштабируемый интерфейс, векторные шрифты и обновлённый рендерер.
- HD-текстуры для настольных версий и сенсорное управление на Android.
- [Настольный лаунчер](docs/launcher.md) для установки и обновления движка и HD-пака, с импортом игровых данных из офлайн-установщика GOG.
- Тактические матчи для двух игроков, в том числе [против LLM-агента](docs/agent-play.md).
- Нативное воспроизведение оригинальных звуков и роликов, собственная реализация лицевой анимации.
- Сравнение оружия в инвентаре с активным оружием персонажа; на Android подробности открываются удержанием пальца.
- Настраиваемое ускорение чужих ходов ×2, ×3 или ×4 в одиночной пошаговой игре. По умолчанию ускорение выключено.
- Справка по текущим клавишам управления и заменитель цифрового блока (numpad) на Mac.

Новые удобства основаны на идеях [Gunnarguy из проекта Silent-Storm-Mac](https://github.com/Gunnarguy/Silent-Storm-Mac) и адаптированы для нашего движка. Они настраиваются в **Настройки → Игра → Удобства**; подробности — в [инструкции](docs/install.md).

| Оригинальные текстуры | HD-текстуры |
| :---: | :---: |
| <a href="assets/screenshots/courtyard-original.webp"><img src="assets/screenshots/courtyard-original.webp" width="400" alt="Двор с оригинальными текстурами"></a> | <a href="assets/screenshots/courtyard-hd.webp"><img src="assets/screenshots/courtyard-hd.webp" width="400" alt="Двор с HD-текстурами"></a> |

## Релизы

- [Последний релиз движка](https://github.com/mrartanis/silent-storm-remaster/releases/latest) · Windows x64, Linux x64, macOS ARM64, Android ARM64.
- [Все релизы](https://github.com/mrartanis/silent-storm-remaster/releases) · Лаунчер входит в релизы движка, HD-пак выходит отдельно.

## Проверено на устройствах

| Платформа | Устройство |
| --- | --- |
| Windows | ПК с NVIDIA GeForce RTX 3070 Ti |
| macOS | Apple M1 Pro, M3 Pro, M4 Pro |
| Android | Xiaomi Redmi Note 12 4G NFC, Google Pixel 10 Pro |
| Linux | CachyOS, AMD Radeon RX 6700 XT, драйвер RADV |

<details>
<summary>Сколько свободных ресурсов нужно игре</summary>

| | Android | Windows | Linux | macOS |
| --- | --- | --- | --- | --- |
| Графика | Vulkan, Android 9+, ARM64 | Direct3D 11 | Vulkan | Metal, Apple silicon, macOS 15+ |
| Свободная ОЗУ | 1,5–2 ГБ (видеопамять общая) | ~1,5 ГБ | ~1,5 ГБ | ~2–2,5 ГБ (видеопамять общая) |
| Видеопамять без HD | — | ~0,6–0,9 ГБ | ~0,6–0,9 ГБ | — |
| Место на диске | ~2,5 ГБ данных + ~40 МБ APK | ~2,5 ГБ данных + ~30 МБ движка | ~2,5 ГБ данных + ~50 МБ движка | ~2,5 ГБ данных + ~70 МБ движка |
| HD-пак | не поддерживается | +2,3 ГБ архив, распакованный больше | +2,3 ГБ архив, распакованный больше | +2,3 ГБ архив, распакованный больше |

Android измерен на Redmi Note 12 (Snapdragon 685) на самых больших картах с графикой «Высокая». Для ПК это оценка по замеру с программным Vulkan при максимальном качестве без HD-пака. Расход памяти с HD-паком не измерялся.

</details>

## Тесты

```sh
python3 tools/run-tests.py --quick                      # быстрые тесты собранного движка
python3 tools/run-tests.py --game-dir <копия данных>    # все тесты, включая работу с оригинальными данными
```

Подробнее — в разделе [Тесты](docs/build.md#тесты) инструкции по сборке.

## Документация

[Установка на компьютере и HD-пак](docs/install.md) · [Android](docs/android.md) · [Сетевая игра](docs/multiplayer.md) · [Сборка](docs/build.md) · [Публикация релизов](docs/releasing.md) · [Лицензия](LICENSE.md)
