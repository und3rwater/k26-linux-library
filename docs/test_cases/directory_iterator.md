# W2-12 — Directory Iterator

Источники: `DataAccessLib.docx` (§3.5, §3.6), `DataAccessLibConnect.h`, `DataAccessLibExportConst.h`, [матрица API](../api_matrix.md).

## Условия тестирования

- C++17, x64, слой Api; пути к DLL и образам — `DAL_LIB_PATH`, `IMAGES_DIR`. Параметризация по образам; тесты независимы.
- Открытые хранилище и ФС; дескрипторы закрываются через RAII в обратном порядке. Временный каталог `T` уникален и очищается после теста; исходный образ не изменяется.
- `GuestPath` преобразует путь из манифеста `/dir1/dir2/nested.txt` в гостевой UTF-16 путь `\.\dir1\dir2\nested.txt` (§3.4.1).
- При неопределённом контракте — изолированная проверка безопасности. Ошибочные коды — по документации; расхождения с DLL — `docs/discrepancies.md`, спорные контракты — [open_questions.md](../open_questions.md#вопросы-w1-12--файлы-и-каталоги) (Q01–Q12).

## Эталоны и обозначения

- `P(path)` — запись в `reference_tree.files[]` из [fs_plan.json](../../images/manifests/fs_plan.json); P.paths — плановые пути файлов и их родительских каталогов.
- `M(path)` — независимый манифест конкретного образа. Обозначения: size — размер, type — тип, paths — перечень путей, children — непосредственные дочерние элементы. Это логические обозначения, не имена полей JSON.
- `h = Open(p)` — успешный CreateFileHandle(fs, GuestPath(p)); `it = Iterator(p)` — открыть каталог и создать итератор после FileIsDir(h).
- **FS**: fs_fat32.img, fs_ext4.img, fs_fat12.img, fs_fat16.img, fs_exfat.img, fs_ntfs.img, fs_ext2.img, fs_ext3.img; **NTFS**: fs_ntfs.img.
- **План** — ожидаемый результат известен из плана или контракта; **Blocked** — отсутствует дополнительный эталон или не определён контракт. Без соответствующего образа или проверенного независимого манифеста запуск любого сценария заблокирован. Фактические эталоны берутся из M, а не из DLL.

Эталонные пути, размеры и содержимое: [эталонное дерево](file_object.md#эталонное-дерево-план-v10). Отдельный пустой каталог в плане не задан.

## Контракты функций

### 1. `CreateDirectoryIteratorHandle` (§3.5.1)

```cpp
DirectoryIteratorHandle __stdcall CreateDirectoryIteratorHandle(FileHandle fileHandle);
```

- **Назначение, параметры и предусловия:** Создаёт дескриптор обхода открытого каталога; предварительно FileIsDir == true.
- **Успешный результат и ошибки:** Валидный дескриптор либо DIRECTORY_ITERATOR_ERROR (-1).
- **Образы:** FS.
- **Тест-кейсы:** DI-01-01…04.

### 2. `DirFirst` (§3.5.2)

```cpp
void __stdcall DirFirst(DirectoryIteratorHandle dirHandle);
```

- **Назначение, параметры и предусловия:** Позиционирует открытый итератор на первый объект; порядок не документирован.
- **Успешный результат и ошибки:** void; при непустом каталоге после вызова есть текущий элемент; ошибки не описаны.
- **Образы:** FS.
- **Тест-кейсы:** DI-02-01…03.

### 3. `DirNext` (§3.5.3)

```cpp
void __stdcall DirNext(DirectoryIteratorHandle dirHandle);
```

- **Назначение, параметры и предусловия:** Переходит к следующему объекту открытого итератора, установленного DirFirst.
- **Успешный результат и ошибки:** void; после последнего элемента DirIsDone == true; поведение для завершённого итератора не описано.
- **Образы:** FS.
- **Тест-кейсы:** DI-03-01…04.

### 4. `DirIsDone` (§3.5.4)

```cpp
bool __stdcall DirIsDone(DirectoryIteratorHandle dirHandle);
```

- **Назначение, параметры и предусловия:** Проверяет конец обхода; открытый и инициализированный итератор.
- **Успешный результат и ошибки:** true после последнего элемента или для пустого каталога; иначе false; отдельный код ошибки не определён.
- **Образы:** FS.
- **Тест-кейсы:** DI-04-01…03.

### 5. `DirFileIsDir` (§3.5.5)

```cpp
bool __stdcall DirFileIsDir(DirectoryIteratorHandle dirHandle);
```

- **Назначение, параметры и предусловия:** Определяет тип текущего объекта; после DirFirst/DirNext, пока !DirIsDone.
- **Успешный результат и ошибки:** true для каталога; false для файла и при ошибке.
- **Образы:** FS.
- **Тест-кейсы:** DI-05-01…03.

### 6. `GetFileNameW` (§3.5.6)

```cpp
int __stdcall GetFileNameW(DirectoryIteratorHandle dirHandle, WCHAR *outFileName = NULL);
```

- **Назначение, параметры и предусловия:** Получает имя без пути в UTF-16. Текущая позиция валидна. NULL — запрос длины; после проверки n >= 0 выделить n+1 WCHAR и повторить на том же элементе.
- **Успешный результат и ошибки:** Число символов без терминального нуля, -1 при ошибке; при записи строка завершается NUL. 10 символов у nested.txt.
- **Образы:** FS.
- **Тест-кейсы:** DI-06-01…03.

### 7. `GetFilePathW` (§3.5.7)

```cpp
int __stdcall GetFilePathW(DirectoryIteratorHandle dirHandle, WCHAR *outFilePath = NULL);
```

- **Назначение, параметры и предусловия:** Получает путь родительского каталога без имени в UTF-16. Текущая позиция валидна. NULL — запрос длины; после проверки n >= 0 выделить n+1 WCHAR и повторить на том же элементе.
- **Успешный результат и ошибки:** Число символов без терминального нуля, -1 при ошибке; при записи строка завершается NUL. Формат завершающего разделителя Q12.
- **Образы:** FS.
- **Тест-кейсы:** DI-07-01…04.

### 8. `GetFullPathW` (§3.5.8)

```cpp
int __stdcall GetFullPathW(DirectoryIteratorHandle dirHandle, WCHAR *outFullPath = NULL);
```

- **Назначение, параметры и предусловия:** Получает полный гостевой путь в UTF-16. Текущая позиция валидна. NULL — запрос длины; после проверки n >= 0 выделить n+1 WCHAR и повторить на том же элементе.
- **Успешный результат и ошибки:** Число символов без терминального нуля, -1 при ошибке; при записи строка завершается NUL. Путь пригоден для CreateFileHandle.
- **Образы:** FS.
- **Тест-кейсы:** DI-08-01…04.

### 9. `CloseDirectoryIterator` (§3.5.9)

```cpp
void __stdcall CloseDirectoryIterator(DirectoryIteratorHandle dirHandle);
```

- **Назначение, параметры и предусловия:** Закрывает валидный итератор до закрытия родительского файлового дескриптора.
- **Успешный результат и ошибки:** void; повторное закрытие/невалидный дескриптор не определены.
- **Образы:** FS.
- **Тест-кейсы:** DI-09-01…04.

## Общие условия обхода

- Для каждого каталога формируется независимый список непосредственных дочерних записей из M. Плановые пользовательские записи корня: hello.txt, empty.txt, small.bin, multi_cluster.bin, dir1, dir with space, Кириллица; NTFS дополнительно stream.txt. Служебные записи проверяются только при известной политике Q04.
- В цикле после DirFirst проверять DirIsDone перед каждым чтением свойств; DirNext вызывать один раз на элемент. При полном M контролировать число итераций по независимому перечню; для частичных проверок — конечный таймаут. Не сравнивать только два результата DLL между собой.
- Для строк сначала запросить n через NULL; после проверки n >= 0 выделить n+1 WCHAR и защитную область, повторить вызов, проверить возвращённую длину, NUL и сохранность защиты. Сравнение UTF-16 через Api, без зависимости от размера wchar_t в Linux. Путь нормализовать только по договорённому формату, не менять регистр имён в эталоне.

## Тест-кейсы

| ID | Функция | Образ | Шаги | Ожидаемый результат | Источник эталона | Тип | Статус |
| --- | --- | --- | --- | --- | --- | --- | --- |
| DI-01-01 | `CreateDirectoryIteratorHandle` | FS | h=Open(/dir1/dir2); FileIsDir(h); it=CreateDirectoryIteratorHandle(h); DirFirst(it); обойти до DirIsDone. | true; it != DIRECTORY_ITERATOR_ERROR; обнаружен nested.txt. | P.path; M.children; §3.5.1 | позитивный | План |
| DI-01-02 | `CreateDirectoryIteratorHandle` | FS | h=Open(/hello.txt); CreateDirectoryIteratorHandle(h) напрямую. | DIRECTORY_ITERATOR_ERROR (-1). | M.type; §3.5.1 | негативный | План |
| DI-01-03 | `CreateDirectoryIteratorHandle` | FS | Открыть отдельный пустой каталог из M; создать итератор, вызвать DirFirst и DirIsDone. | Действительный it; true у действительно пустого каталога при согласованной политике служебных записей. | M.children; Q04 | граничный | Blocked: пустой каталог/Q04 |
| DI-01-04 | `CreateDirectoryIteratorHandle` | FS | CreateDirectoryIteratorHandle(FILE_OBJECT_ERROR) в изолированном процессе. | DIRECTORY_ITERATOR_ERROR (-1) при ошибке; отсутствие аварии. | §3.5.1 | негативный | План |
| DI-02-01 | `DirFirst` | FS | it=Iterator(/dir1/dir2); DirFirst(it); проверить DirIsDone; собрать имена. | false в начале; в обходе найден nested.txt; порядок не проверяется. | P.path; M.children | позитивный | План |
| DI-02-02 | `DirFirst` | FS | Вызвать DirFirst(DIRECTORY_ITERATOR_ERROR) в отдельном процессе. | Без аварии; void, код не определён. | Q11 | негативный | Blocked: Q11 |
| DI-02-03 | `DirFirst` | FS | it=Iterator(/dir1); DirFirst; собрать полный обход A; повторить DirFirst на том же it и собрать B. | A и B совпадают с M.children(/dir1) с учётом правил служебных записей, пользовательский dir2 присутствует. Не проверять порядок. | M.children; Q04 | граничный | Blocked: полный перечень |
| DI-03-01 | `DirNext` | FS | it=Iterator(/); DirFirst; пока !DirIsDone, получить имя/тип, вызвать DirNext; сравнить пользовательские элементы с плановым перечнем P. | Каждый из 7 плановых пользовательских элементов, 8 в NTFS, встречается один раз. Полный перечень проверяется отдельно (DI-I01). | P.paths; M.children; Q04 | позитивный | План |
| DI-03-02 | `DirNext` | FS | В отдельном процессе вызвать DirNext(DIRECTORY_ITERATOR_ERROR). | Отсутствие аварии; void. | Q11 | негативный | Blocked: Q11 |
| DI-03-03 | `DirNext` | FS | На валидном it выполнить DirNext для последнего элемента подтверждённого перечня M. | После последнего элемента DirIsDone(it)==true. | M.children; §3.5.3–4 | граничный | Blocked: полный перечень |
| DI-03-04 | `DirNext` | FS | В отдельном процессе вызвать DirNext(it) после DirIsDone(it)==true. | Отсутствие аварии; дальнейшее состояние не определено. | Q11 | граничный | Blocked: Q11 |
| DI-04-01 | `DirIsDone` | FS | it=Iterator(/dir1/dir2); DirFirst; проверить DirIsDone; выполнить полный обход с таймаутом и проверить после последнего элемента. | false до завершения, true после последнего; nested.txt найден. | P.path; M.children; §3.5.4 | позитивный | План |
| DI-04-02 | `DirIsDone` | FS | В отдельном процессе DirIsDone(DIRECTORY_ITERATOR_ERROR). | Отсутствие аварии; результат bool при неверном дескрипторе не определён. | Q11 | негативный | Blocked: Q11 |
| DI-04-03 | `DirIsDone` | FS | it=Iterator(пустой каталог из M); DirFirst; вызвать DirIsDone. | true для действительно пустого каталога. | M.children; Q04 | граничный | Blocked: пустой каталог |
| DI-05-01 | `DirFileIsDir` | FS | Обойти корень, найти hello.txt и dir1; для каждого вызвать DirFileIsDir на текущей позиции. | hello.txt=false, dir1=true. | P.path; M.type | позитивный | План |
| DI-05-02 | `DirFileIsDir` | FS | В изолированной проверке вызвать DirFileIsDir(DIRECTORY_ITERATOR_ERROR). | false при ошибке; HasError не обязателен. | §3.5.5; Q02 | негативный | План |
| DI-05-03 | `DirFileIsDir` | FS | Обойти /dir1 и /Кириллица; вызвать DirFileIsDir для dir2 и файл.txt. | dir2=true; файл.txt=false. | P.path; M.type | граничный | План |
| DI-06-01 | `GetFileNameW` | FS | В /dir1/dir2 установить it на nested.txt; GetFileNameW(it,NULL), затем GetFileNameW(it,buf) с n+1 WCHAR. | n=10, второй вызов=10, buf[10]=NUL, строка nested.txt. | P.path; §3.5.6 | позитивный | План |
| DI-06-02 | `GetFileNameW` | FS | Вызвать GetFileNameW(DIRECTORY_ITERATOR_ERROR,NULL). | -1; не выделять буфер при отрицательной длине. | §3.5.6 | негативный | План |
| DI-06-03 | `GetFileNameW` | FS | Параметризовать /Кириллица/файл.txt и /dir with space/file one.txt; на каждом элементе выполнить двухпроходное чтение с защитной областью. | файл.txt — 8 кодовых единиц, file one.txt — 12; NUL на позиции n, защита цела. | P.path, encoding; §3.5.6 | граничный | План |
| DI-07-01 | `GetFilePathW` | FS | Установить it на nested.txt в /dir1/dir2; GetFilePathW(it,NULL), затем выделить n+1 WCHAR и повторить. | Нормализованный родительский путь /dir1/dir2, без имени; NUL и n равен длине полученной UTF-16 строки; конечный разделитель Q12. | P.path; §3.5.7; Q12 | позитивный | План |
| DI-07-02 | `GetFilePathW` | FS | GetFilePathW(DIRECTORY_ITERATOR_ERROR,NULL). | -1. | §3.5.7 | негативный | План |
| DI-07-03 | `GetFilePathW` | FS | Параметризовать /Кириллица/файл.txt и /dir with space/file one.txt; получить родительский путь с двухпроходным буфером. | Нормализованные /Кириллица и /dir with space, без имени файла; NUL, защита цела. | P.path; Q12 | граничный | План |
| DI-07-04 | `GetFilePathW` | FS | Для hello.txt в корне получить GetFilePathW; проверить, какой raw-формат обозначает корень. | Нормализованный /; точное сырое представление и длина корня после Q12. | M(/).path; Q12 | граничный | Blocked: Q12 (сырой формат) |
| DI-08-01 | `GetFullPathW` | FS | Установить it на nested.txt; GetFullPathW(it,NULL), выделить n+1 WCHAR; повторить; передать полученный путь напрямую в CreateFileHandle. | Путь соответствует GuestPath(/dir1/dir2/nested.txt); длина 23 WCHAR без NUL, терминальный NUL; объект успешно открыт, размер 6. | P.path,size; §3.5.8 | позитивный | План |
| DI-08-02 | `GetFullPathW` | FS | GetFullPathW(DIRECTORY_ITERATOR_ERROR,NULL). | -1. | §3.5.8 | негативный | План |
| DI-08-03 | `GetFullPathW` | FS | Параметризовать /Кириллица/файл.txt и /dir with space/file one.txt; получить полный путь через два вызова; открыть напрямую, прочитать основной поток. | Полные пути соответствуют GuestPath из P (21 и 30 WCHAR без NUL); 12 байт Привет (UTF-8) и 3 байта One; NUL и защита цела. | P.path,size,content; M | граничный | План |
| DI-08-04 | `GetFullPathW` | FS | Для hello.txt в корне получить GetFullPathW; открыть возвращённый путь. | GuestPath(/hello.txt), 12 WCHAR без NUL; 5 байт Hello, действительный h. | P.path,size,content | граничный | План |
| DI-09-01 | `CloseDirectoryIterator` | FS | it=Iterator(/dir1/dir2); выполнить обход; закрыть итератор, снять владение RAII; создать новый итератор на том же h, повторить обход, закрыть. | Оба обхода содержат nested.txt; числовой дескриптор может переиспользоваться. | P.path; §3.5.9 | позитивный | План |
| DI-09-02 | `CloseDirectoryIterator` | FS | В отдельном процессе CloseDirectoryIterator(DIRECTORY_ITERATOR_ERROR). | Отсутствие аварии; void. | Q10 | негативный | Blocked: Q10 |
| DI-09-03 | `CloseDirectoryIterator` | FS | Закрыть валидный it до конца обхода, снять владение; открыть новый итератор и выполнить обход. | Новый it действителен; nested.txt найден. | P.path; §3.5.9 | граничный | План |
| DI-09-04 | `CloseDirectoryIterator` | FS | В отдельном процессе повторно закрыть один it после снятия владения, без промежуточного создания. | Отсутствие аварии; точная диагностика не определена. | Q10 | граничный | Blocked: Q10 |

## Интеграционные сценарии

| ID | Образы | Шаги | Ожидаемый результат | Источник эталона | Статус |
| --- | --- | --- | --- | --- | --- |
| DI-I01 | fs_fat32.img, fs_ext4.img, fs_ntfs.img | Открыть корень; для каждого каталога из M создать отдельный итератор, DirFirst → DirIsDone/DirNext → GetFileNameW, GetFilePathW, GetFullPathW, DirFileIsDir; собрать пути и типы; не рекурсировать в служебные записи; закрыть итераторы и h. | Все пользовательские пути из P (7 файлов + 4 каталога без корня; NTFS + stream.txt) присутствуют один раз; полное множество по M и Q04. Порядок не проверяется. | P.paths; M.children,type; Q04/Q12 | Blocked: полный перечень |
| DI-I02 | fs_fat32.img, fs_ext4.img, fs_ntfs.img | Обойти /dir1/dir2, /Кириллица, /dir with space; для каждого заданного файла получить полный путь, открыть напрямую, проверить FileIsDir, размер, позицию 0 и прочитать весь файл; закрыть. | nested.txt: 6 байт Nested; файл.txt: 12 байт UTF-8 Привет; file one.txt: 3 байта One. Каждый путь совпадает с GuestPath из P, тип файл. | P.path,size,content,encoding; M | План |
| DI-I03 | fs_fat32.img, fs_ext4.img, fs_ntfs.img | Открыть /dir1; полный обход A; DirFirst на том же it → обход B; закрыть it, создать новый → обход C; закрыть. | A, B и C совпадают с независимым M.children(/dir1), dir2 найден в каждом; без дубликатов, порядок не учитывается. | M.children; Q04 | Blocked: полный перечень |
