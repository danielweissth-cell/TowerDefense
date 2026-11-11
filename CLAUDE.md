# CLAUDE.md: правила проекта Tower Defense (UE5)

Этот файл Claude читает в начале каждой сессии. Здесь правила, которые действуют всегда.
Если правило мешает, его меняют **здесь** (а не обходят молча).

## 0. Перед любой работой
1. Прочитать [PLAN.md](PLAN.md): там текущий этап и что уже сделано (чекбоксы).
2. Прочитать [DECISIONS.md](DECISIONS.md): там принятые решения. **Не пересматривать их** без явной просьбы пользователя.
3. Если задача не вписывается в план или противоречит решению, сначала спросить.

## 1. О пользователе и общении
- Общение **на русском**. Код, имена, комментарии в коде на **английском**.
- Пользователь **новичок в UE5**. Объяснять шаги в редакторе подробно: какое меню, какая кнопка, что выбрать.
  Термины UE давать на английском (как в интерфейсе редактора), с пояснением по-русски.
- Пользователь хочет «сразу правильно». Не делать временных костылей «потом переделаем».
  Если упрощение необходимо, явно сказать и записать в DECISIONS.md.

## 2. Как работаем
- **Сначала план, потом код.** Перед этапом/крупной задачей написать короткий план и дождаться «ок».
- Работаем **маленькими шагами**: один шаг → пользователь компилирует и проверяет в редакторе → коммит → дальше.
- Не делать больше, чем просили. Не трогать несвязанный код «заодно».
- После завершения шага обновить чекбоксы в PLAN.md.
- Новое архитектурное решение → запись в DECISIONS.md.
- Не создавать лишних файлов-документов. Документация проекта это: `CLAUDE.md`, `PLAN.md`, `DECISIONS.md`.

## 3. Архитектура (обязательно)
- **Игра только одиночная.** Никакой репликации (`Replicated`, `Server`/`Client` RPC, `HasAuthority`-логики) не писать.
- **Платформы: iPhone (iOS) и Android (DECISIONS №124).** Любое решение проверять вопросом «как это будет на телефоне?» (на обоих):
  управление пальцем, мобильный рендерер (без Lumen/Nanite), производительность, батарея, Safe Zone, размер сборки.
  Ввод делать так, чтобы работал и тач (на телефоне), и мышь (в редакторе для тестов).
- **Классификация через Gameplay Tags** (`Enemy.Air`, `Damage.Fire`, `Status.Slowed`…), не через enum-ы и цепочки `if`.
- **Урон** передаётся только структурой `FTDDamageInfo`, никогда голым `float`.
- Враги/снаряды/эффекты создаются **только через `UTDSpawnSubsystem`**, не прямым `SpawnActor` из игрового кода.
- Для каждой новой механики сразу добавлять средства отладки (чит-команда в `UTDCheatManager`, debug-отрисовка).
- **C++** содержит всю игровую логику и правила. **Blueprints** содержат только внешний вид, звук, визуальные мелочи
  (наследники C++ классов). **UI (UMG)** только отображает и отправляет команды, логики в нём нет.
- **Все числа баланса в Data Assets** (`UTD...Data`). Никаких магических чисел в коде и BP.
- Системы общаются через **делегаты/события**, а не через жёсткие ссылки друг на друга.
  UI подписывается на события GameState, а не опрашивает его в Tick.
- Общие возможности оформлять **компонентами** (`UTDHealthComponent` и т.п.), а не копипастой в классах.
- Глобальные менеджеры делать как **Subsystem** (World / GameInstance), не синглтоны и не «менеджер-акторы» на карте.
- **Tick выключен по умолчанию** (`PrimaryActorTick.bCanEverTick = false`), включать только когда реально нужен.
  Для периодических действий использовать таймеры.
- Враги двигаются по сплайну без `CharacterMovementComponent`.
- Описание объектов в Data Assets, цифры баланса в Data Tables.
- Ввод только через **Enhanced Input**.
- Структура классов и папок как в PLAN.md, раздел 3. Новые папки не выдумывать без причины.

## 3.1 Локализация: английский + русский (обязательно с первого дня)
- Исходный язык **английский**, перевод на русский через стандартную систему UE (Localization Dashboard).
- **Весь текст, который видит игрок, хранится как `FText`.** Никогда не `FString`/`FName` для отображаемого текста.
  `FString` только для логов, путей, отладки.
- Тексты берутся из **String Tables** (`ST_UI`, `ST_Towers`, `ST_Enemies`, `ST_Tutorial`…), а не пишутся прямо в виджетах и Data Assets.
  В C++: `LOCTEXT`/`NSLOCTEXT` или `FText::FromStringTable`. В Data Assets: поля `FText` (имя, описание башни).
- Текст **не склеивается** из кусков (`"Wave " + N`). Только `FText::Format` с именованными аргументами:
  `"Wave {Current} of {Total}"`. В русском другой порядок слов, склейка ломает перевод.
- **Множественное число:** русский язык требует форм one/few/many («1 враг / 2 врага / 5 врагов»).
  Использовать синтаксис плюралов FText: `{Count}|plural(one=enemy,other=enemies)`.
- Числа, проценты, время форматировать через `FText::AsNumber` / `AsPercent` / `AsTimespan`, не вручную.
- **Шрифт обязан поддерживать кириллицу** (проверять при выборе любого шрифта).
- Русский текст примерно на 30% длиннее английского: виджеты **тянутся по содержимому**, а не фиксированной ширины.
  Проверять каждый экран на обоих языках.
- Ключи текстов осмысленные: `Tower.Cannon.Name`, `UI.HUD.Gold`, а не случайные GUID.
- Язык выбирается автоматически по системе, можно сменить в настройках; выбор сохраняется.
- Шрифт интерфейса: `FNT_Rubik` (`Content/TD/UI/Fonts/`, начертания Regular / Medium / Bold). Другие шрифты не добавлять без причины.
- **Обновление переводов** (после любого изменения текстов). Цель локализации `Game`, настройки в `Config/DefaultEditor.ini`,
  сценарии в `Config/Localization/Game_*.ini`. Claude запускает их сам из терминала:
  `"/Users/Shared/Epic Games/UE_5.8/Engine/Binaries/Mac/UnrealEditor-Cmd" "$PWD/TowerDefense.uproject" -run=GatherText -config="Config/Localization/Game_<Gather|Compile|GenerateReports>.ini" -Unattended`
  Порядок: Gather → перевод в `Content/Localization/Game/ru/Game.archive` (UTF-16, править с сохранением кодировки) → Compile → GenerateReports.
  Если настройки цели менялись в `DefaultEditor.ini` при открытом редакторе, перед открытием Localization Dashboard редактор перезапустить,
  иначе он перезапишет файл старыми настройками.

## 4. Стиль C++ (Epic Coding Standard)
- Префикс проекта **`TD`** для всех классов: `ATDTowerBase`, `UTDHealthComponent`, `FTDWaveEntry`, `ETDTargetingMode`.
- Префиксы UE: `A` актор, `U` UObject/компонент, `F` структура, `E` enum, `I` интерфейс, `b` для bool (`bIsDead`).
- Имена: `PascalCase` для всего (типы, функции, переменные). Понятные полные имена, без сокращений (`FireRate`, а не `fr`).
- Один класс = один `.h` + один `.cpp`, имя файла = имя класса без префикса (`TDTowerBase.h`).
- В `.h` минимум `#include`, использовать forward declarations. `#include "X.generated.h"` последним.
- `UPROPERTY` всегда с категорией: `UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tower")`.
  - `EditDefaultsOnly` для настроек класса, `VisibleAnywhere` для компонентов, `EditInstanceOnly` только для того, что ставится на уровне.
  - Указатели на UObject: `TObjectPtr<>` в полях класса.
- `UFUNCTION(BlueprintCallable / BlueprintPure / BlueprintImplementableEvent / BlueprintNativeEvent)` только где это реально нужно BP.
- Порядок в классе: `public` → `protected` → `private`; сначала функции, потом поля.
- `const` везде, где можно. Проверки на `nullptr` / `IsValid()` перед использованием.
- Ошибки: `ensure`/`check` для ошибок программиста, `UE_LOG(LogTD, ...)` для логов. Своя категория лога `LogTD`.
- Комментарии на английском, коротко: *зачем*, а не *что*. `/** */` у публичных функций и у неочевидных UPROPERTY
  (такой комментарий виден как подсказка в редакторе). Очевидное не комментировать.
- Форматирование по `.clang-format` в корне проекта (табы, фигурные скобки на новой строке).
- Никаких предупреждений компилятора в коммите.

## 5. Имена ассетов в редакторе
`BP_` Blueprint · `DA_` Data Asset · `DT_` Data Table · `WBP_` виджет · `M_` материал · `MI_` инстанс материала ·
`SM_` статичный меш · `SK_` скелетный меш · `T_` текстура · `NS_` Niagara · `S_`/`SC_` звук/cue · `SCL_` класс звука (Sound Class) · `SMX_` звуковой микс (Sound Mix) · `SCN_` ограничение одновременных звуков (Sound Concurrency) ·
`IA_` Input Action · `IMC_` Input Mapping Context · `L_` уровень (карта) · `ST_` String Table · `FNT_` шрифт (Font) · `FF_` начертание (Font Face).
Все ассеты проекта внутри `Content/TD/`.

## 6. Git
- Коммитить только когда пользователь просит или после проверенного шага с его согласия.
- Сообщение коммита на английском, в повелительном наклонении: `Add tower targeting modes`.
- Бинарные ассеты через Git LFS. Не коммитить `Binaries/`, `Intermediate/`, `Saved/`, `DerivedDataCache/`.

## 7. Окружение (проверено 2026-10-16)
- Mac на Apple Silicon (arm64), macOS 26.6.2.
- **Unreal Engine 5.8.4**: `/Users/Shared/Epic Games/UE_5.8`. Версию движка (5.8) посреди проекта **не меняем**; исправляющие обновления
  5.8.x допустимы с согласия пользователя (DECISIONS №125), после них пересобрать код и проверить сборку на телефоне.
- **Xcode 27.0** (`/Applications/Xcode.app`). UE 5.8 поддерживает Xcode 15.2–27.9, рекомендованная версия 26.1.1.
  Если сборка падает со странными ошибками компилятора, первым делом проверить версию Xcode.
- Компоненты сборки под **iOS и Android** изначально **не были установлены** (нет `Engine/Binaries/IOS`, проверено 2026-10-17).
  Ставятся в Epic Games Launcher: Library → 5.8 → ▼ → Options → Target Platforms.
- **Android** (DECISIONS №124): поддержка ставится в Epic Games Launcher (Target Platforms → Android). Android Studio
  с SDK в `~/Library/Android/sdk` (платформа android-36, build-tools 36.0.0, CMake 3.22.1), NDK `28.2.13676358`
  (UE 5.8 принимает r27c–r29). Java для Gradle: **21** из Homebrew (`/opt/homebrew/opt/openjdk@21`), Java 25 из Android Studio не подходит.
  Графика только Vulkan, только arm64, текстуры ASTC.
- iOS: сборка через Xcode, для запуска на iPhone нужен аккаунт Apple Developer.
- Git 2.54 установлен; Git LFS 3.8.0 установлен через Homebrew (`/opt/homebrew`), `git lfs install` выполнен.
- Редактор кода: **Antigravity IDE** (на основе VS Code), открывать папку `~/Developer/TowerDefense`.
- Корень UE-проекта: `~/Developer/TowerDefense`, файл проекта `TowerDefense.uproject`.
  **Не класть проект в Desktop / Documents:** они синхронизируются с iCloud, iCloud добавляет атрибуты файлам и ломает подпись iOS (DECISIONS №42).
- **Подключение к редактору: встроенный плагин Epic «Unreal MCP»** (`Engine/Plugins/Experimental/ModelContextProtocol`).
  - Сервер поднимается внутри открытого редактора: `http://127.0.0.1:8000/mcp`, клиент настроен в `.mcp.json`.
  - Работает **только когда редактор открыт**. Если MCP-инструменты недоступны, попросить пользователя открыть проект.
  - Включаемые наборы инструментов: `EditorToolset`, `LiveCodingToolset`, `GameplayTagsToolset`, `UMGToolSet`,
    `AutomationTestToolset`, `ConfigSettingsToolset`. Не включать `AllToolsets` (много лишнего).
  - Автозапуск сервера: `Config/DefaultEditorPerProjectUserSettings.ini` →
    `[/Script/ModelContextProtocolEngine.ModelContextProtocolSettings]` `bAutoStartServer=True`.
  - Плагин экспериментальный: если инструмент ведёт себя странно, сделать то же через C++ или Python, а не «чинить» плагин.
  - Через MCP создаём и настраиваем ассеты/BP/уровни. **Игровая логика всё равно пишется в C++** (см. раздел 3).
  - **Live Coding на Mac недоступен** (`LiveCodingToolset` отвечает «not available»). После правки C++: сохранить ассеты,
    закрыть редактор (`osascript -e 'tell application "UnrealEditor" to quit'`), собрать через `Build.sh`, открыть `TowerDefense.uproject`.
    **Собирать только когда процесса `UnrealEditor` уже нет** (ждать `until ! pgrep -x UnrealEditor`): если редактор ещё жив,
    сборка уходит в файл горячей подгрузки (`...-0001.dylib`), редактор подхватывает его на лету и падает, а основной модуль
    остаётся старым. После такого падения окно отчёта о сбое (CrashReportClient) держит порт MCP 8000: его закрыть.
  - Чего нет в MCP и как обойти: создание уровня (commandlet `-run=pythonscript` с `-EnablePlugins=PythonScriptPlugin`, `unreal.WorldFactory`);
    консольные команды в игре (их вводит пользователь). Массив через `set_properties` нельзя одновременно удлинить и изменить:
    сначала дописать элементы, потом править.
    **Точки сплайна (дорога, воздушный маршрут) через `set_properties` не менять: редактор падает** (массивы позиций,
    поворотов и масштабов растут по очереди, проверка в `FSplineCurves::UpdateSpline` срабатывает). Точки менять
    скриптом commandlet через `SplineComponent` (`clear_spline_points` / `add_spline_point`) при закрытом редакторе.
  - **Вложенные виджеты хранят свою копию настроек.** Если новое поле (например, формат текста) задано в `WBP_X` уже после того,
    как `WBP_X` положили внутрь другого виджета (`WBP_GameHUD`), у вложенной копии поле может остаться пустым. После правки
    настроек виджета проверить его копии в родительских виджетах (`get_properties` на `WBP_Parent:WidgetTree.ИмяКопии`).
    Правка такой копии через `set_properties` не помечает `WBP_Parent` изменённым, и `save_assets` его не сохраняет:
    перед сохранением поставить метку `update_metadata_tags {"TDTouch":"1"}`, перед коммитом снять её скриптом `clean_tag.py`.
  - **Тексты (`FText`) через MCP не «читать и записывать обратно».** `get_properties` отдаёт текст простой строкой, и при записи
    назад ссылка на String Table теряется: в игре остаётся английский. Меняя массив или структуру с текстами, заново задавать
    каждое текстовое поле как `LOCTABLE("/Game/TD/Localization/ST_X.ST_X", "Ключ")`. Проверка: Python `unreal.TextLibrary.text_is_from_string_table`.
  - **Словари (`TMap`) в Data Table через MCP `set_rows` не править:** при каждом вызове стираются словари у всех остальных строк
    (так пропадали сопротивления врагов в `DT_EnemyStats`). Словари задавать скриптом commandlet при закрытом редакторе:
    `DataTableFunctionLibrary.export_data_table_to_json_string` → правка → `fill_data_table_from_json_string`; проверка через
    `get_data_table_column_as_string`. Массивы структур (`OnHitEffects`) не страдают.
    Выгрузка в JSON сама теряет словари: перед `fill` каждый словарь задавать заново полностью, даже если правишь другое поле
    (сопротивления врагов: скрипт с полным списком `'(TagName="Damage.Physical")': 0.5`).
  - **Флаги использования материалов (Usage):** редактор ставит их сам при первом показе (например, `Used with Instanced Static Meshes`),
    но НЕ сохраняет. Сборка для телефона берёт файл с диска, и меш с таким материалом там не рисуется. Новому материалу ставить нужные флаги
    явно и сохранять сразу при создании.
- Полезные пути движка:
  - Сборка из терминала: `"/Users/Shared/Epic Games/UE_5.8/Engine/Build/BatchFiles/Mac/Build.sh"`
  - Редактор: `"/Users/Shared/Epic Games/UE_5.8/Engine/Binaries/Mac/UnrealEditor.app"`
  - Логи редактора: `~/Library/Logs/Unreal Engine/TowerDefenseEditor/`.
  - Сборка на iPhone (из корня проекта, телефон подключён кабелем):
    `"/Users/Shared/Epic Games/UE_5.8/Engine/Build/BatchFiles/RunUAT.sh" BuildCookRun -project="$PWD/TowerDefense.uproject" -platform=IOS -clientconfig=Development -build -cook -stage -pak -iostore -package -deploy -device=<UDID> -nop4 -utf8output -unattended`
    UDID: `xcrun devicectl list devices`. Подпись: бесплатная Personal Team, профиль создан через xcodebuild с `-allowProvisioningDeviceRegistration`.
    Если шаг deploy падает с «No device found with udid» (бывает, когда телефон подключён по сети, без hostname), сборка уже готова:
    `xcrun devicectl device install app --device <UDID> Binaries/IOS/TowerDefense.app`.
  - Сборка для Android (из корня проекта; переменные окружения обязательны, UE берёт SDK, NDK и Java из них):
    `export ANDROID_HOME=$HOME/Library/Android/sdk NDKROOT=$HOME/Library/Android/sdk/ndk/28.2.13676358 JAVA_HOME=/opt/homebrew/opt/openjdk@21/libexec/openjdk.jdk/Contents/Home`
    `"/Users/Shared/Epic Games/UE_5.8/Engine/Build/BatchFiles/RunUAT.sh" BuildCookRun -project="$PWD/TowerDefense.uproject" -platform=Android -cookflavor=ASTC -clientconfig=Development -build -cook -stage -pak -iostore -package -nop4 -utf8output -unattended`
    Готовый файл: `Binaries/Android/TowerDefense-arm64.apk`. Gradle при первой сборке скачивает себя с `services.gradle.org`;
    если обрыв по таймауту, удалить недокачанный `~/.gradle/wrapper/dists/gradle-*/*/…zip.part` и запустить упаковку снова (`-skipcook`).
    Установка: `~/Library/Android/sdk/platform-tools/adb install -r <apk>`. Тестовый телефон Redmi 12C отклоняет установку
    с компьютера (`INSTALL_FAILED_USER_RESTRICTED`), поэтому файл кладётся в «Загрузки» (`adb push <apk> /sdcard/Download/TowerDefense.apk`),
    а пользователь ставит его из «Проводника».
