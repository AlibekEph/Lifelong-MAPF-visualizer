# Lifelong MAPF Visualizer

Минималистичный визуализатор для сценариев *lifelong* MAPF: несколько эпизодов подряд, переключение между ними и наглядное отображение новых целей. Основан на [Kei18/mapf-visualizer](https://github.com/Kei18/mapf-visualizer/commits/master), но вынесен в отдельный проект с поддержкой серии планов.

## Возможности
- Принимает несколько файлов планов и крутит их по очереди (цикл или ручное переключение `n` / `b`).
- Показывает текущие цели каждого эпизода отдельными квадратами.
- Настраиваемая анимация: пауза (`p`), скорость (стрелки up/down), перемотка (стрелки left/right), линейные/пошаговые линии пути (`v`), сетка (`G`), зум (`i` / `o`), скриншот (`space`).
- Экранное GUI с ползунком времени и скоростью.

## Установка
Требуется C++17 и [openFrameworks 0.12.0](https://openframeworks.cc/download/). Пример для macOS (аналогично для Linux, замените архив на linux-версию):

```sh
git clone git@github.com:AlibekEph/Lifelong-MAPF-visualizer.git
cd Lifelong-MAPF-visualizer

# Скачать openFrameworks в third_party/
mkdir -p third_party
curl -L -o third_party/openFrameworks.tar.gz \
  https://github.com/openframeworks/openFrameworks/releases/download/0.12.0/of_v0.12.0_osx_release.tar.gz
tar -xzvf third_party/openFrameworks.tar.gz -C third_party --strip-components=1 --one-top-level=openFrameworks

# Подтянуть бинарные зависимости OF
cd third_party/openFrameworks
scripts/osx/download_libs.sh   # на Linux: scripts/linux/ubuntu/download_libs.sh
cd -
```

> Замечание для macOS/Apple Silicon: если линковщик ругается на `framework 'AGL' not found`, удалите `AGL` из списка `PLATFORM_FRAMEWORKS` в файле `third_party/openFrameworks/libs/openFrameworksCompiled/project/osx/config.osx.default.mk` (строка с `PLATFORM_FRAMEWORKS += AGL`).

## Сборка
```sh
make -j4
# бинарь появится в bin/mapf-visualizer-lifelong.app/Contents/MacOS/mapf-visualizer-lifelong
```

## Запуск
Формат аргументов: `<map> <plan1> [plan2 ...] [--capture-only]`.

Пример с демо-эпизодами:
```sh
bin/mapf-visualizer-lifelong.app/Contents/MacOS/mapf-visualizer-lifelong \
  assets/lifelong-grid-5x5.map \
  assets/lifelong-ep1.txt \
  assets/lifelong-ep2.txt
```

Каждый файл плана имеет строки вида:
```
0:(x0,y0),(x1,y1),...
1:(x0,y0),(x1,y1),...
```
где `(x,y)` — клетка, шаги перечислены по времени. Последняя конфигурация каждой строки используется как цель эпизода.

## Клавиши управления
- `p` — play/pause
- `l` — циклировать эпизоды
- `n` / `b` — следующий / предыдущий эпизод
- `r` — сброс времени эпизода
- `v` — переключить режим линий (к цели / по пути / нет линий)
- `g` — показывать цели
- `f` — показывать id агентов/клеток
- Стрелки left/right — перемотка, up/down — скорость
- `i` / `o` — зум
- `G` — сетка
- `space` — PDF-скриншот на Desktop

## Ссылки
- Оригинальный визуализатор: https://github.com/Kei18/mapf-visualizer/commits/master/
