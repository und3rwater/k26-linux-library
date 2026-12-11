# W2-12 — File Object

Источники: `DataAccessLib.docx` (§3.4, §3.6), `DataAccessLibConnect.h`, `DataAccessLibExportConst.h`, [матрица API](../api_matrix.md).

## Условия тестирования

- C++17, x64, слой Api; пути к DLL и образам — `DAL_LIB_PATH`, `IMAGES_DIR`. Параметризация по образам; тесты независимы.
- Открытые хранилище и ФС; дескрипторы закрываются через RAII в обратном порядке. Временный каталог `T` уникален и очищается после теста; исходный образ не изменяется.
- `GuestPath` преобразует путь из манифеста `/dir1/dir2/nested.txt` в гостевой UTF-16 путь `\.\dir1\dir2\nested.txt` (§3.4.1).
- При неопределённом контракте — изолированная проверка безопасности. Ошибочные коды — по документации; расхождения с DLL — `docs/discrepancies.md`, спорные контракты — [open_questions.md](../open_questions.md#вопросы-w1-12--файлы-и-каталоги) (Q01–Q12).

## Эталоны и обозначения

- `P(path)` — запись в `reference_tree.files[]` из [fs_plan.json](../../images/manifests/fs_plan.json); P.paths — плановые пути файлов и их родительских каталогов.
- `M(path)` — независимый манифест конкретного образа. Обозначения: size — размер, type — тип, sha1/sha256 — хеши, streams — потоки с индексами, record_id — идентификатор записи, timestamps — временные метки, attributes — атрибуты, paths — перечень путей, children — дочерние элементы, cluster_size — размер кластера ФС. Это логические обозначения, не имена полей JSON.
- `B(path,i,n)` — n байт эталонного содержимого с позиции i: UTF-8 для текста, (7 × j + 3) mod 251 для бинарных файлов.
- `h = Open(p)` — успешный CreateFileHandle(fs, GuestPath(p)).
- **FS**: fs_fat32.img, fs_ext4.img, fs_fat12.img, fs_fat16.img, fs_exfat.img, fs_ntfs.img, fs_ext2.img, fs_ext3.img; **NTFS**: fs_ntfs.img; **EXT**: fs_ext2/3/4.img; **FAT**: fs_fat12/16/32.img, fs_exfat.img.
- **План** — ожидаемый результат известен из плана или контракта; **Blocked** — отсутствует дополнительный эталон или не определён контракт. Без соответствующего образа или проверенного независимого манифеста запуск любого сценария заблокирован. Фактические эталоны берутся из M, а не из DLL.

## Эталонное дерево (план v1.0)

| Путь | Размер, байт | Содержимое |
|---|---:|---|
| `/hello.txt` | 5 | `Hello` |
| `/empty.txt` | 0 | пусто |
| `/small.bin` | 100 | byte[i] = (i * 7 + 3) mod 251, где i начинается с 0 |
| `/multi_cluster.bin` | 200000 | byte[i] = (i * 7 + 3) mod 251, где i начинается с 0 |
| `/dir1/dir2/nested.txt` | 6 | `Nested` |
| `/dir with space/file one.txt` | 3 | `One` |
| `/Кириллица/файл.txt` | 12 | `Привет` |
| `/stream.txt` | 5 | `Hello` (только NTFS; ADS secret: 10 байт, SecretData) |

Каталоги: `/`, `/dir1`, `/dir1/dir2`, `/dir with space`, `/Кириллица`. Плановое mtime: `2024-01-01T00:00:00Z`; NFC, UTF-8. `/empty.txt` — пустой файл. Отдельный пустой каталог в плане не задан.

## Контракты функций

### 1. `CreateFileHandle` (§3.4.1)

```cpp
FileHandle __stdcall CreateFileHandle(FileSystemHandle fileSystemHandle, const WCHAR *fullPath);
```

- **Назначение, параметры и предусловия:** Открывает объект по полному пути; открытая ФС, корректная UTF-16 строка с терминатором и префиксом `\.\`.
- **Успешный результат и ошибки:** Действительный FileHandle; при ошибке FILE_OBJECT_ERROR (-1).
- **Образы:** FS.
- **Тест-кейсы:** FO-01-01…06.

### 2. `CreateFileHandleByRecordId` (§3.4.2)

```cpp
FileHandle __stdcall CreateFileHandleByRecordId(FileSystemHandle fileSystemHandle, ULONGLONG recordId);
```

- **Назначение, параметры и предусловия:** Открывает запись по числовому ID; активная ФС, ID из независимого манифеста. В NTFS объект полноценный; Ext* — путь неизвестен.
- **Успешный результат и ошибки:** FileHandle либо FILE_OBJECT_ERROR (-1); FAT/exFAT/HFS+/DFS/архивы не поддерживаются.
- **Образы:** NTFS, EXT, FAT.
- **Тест-кейсы:** FO-02-01…05.

### 3. `FileIsDir` (§3.4.3)

```cpp
bool __stdcall FileIsDir(FileHandle fileHandle);
```

- **Назначение, параметры и предусловия:** Определяет тип открытого объекта.
- **Успешный результат и ошибки:** true для каталога; false для файла и при ошибке.
- **Образы:** FS.
- **Тест-кейсы:** FO-03-01…03.

### 4. `GetNumberOfStreams` (§3.4.4)

```cpp
int __stdcall GetNumberOfStreams(FileHandle fileHandle);
```

- **Назначение, параметры и предусловия:** Количество потоков открытого объекта; основной поток имеет индекс 0; несколько потоков только NTFS и виртуальные почтовые ФС.
- **Успешный результат и ошибки:** Число потоков либо -1 при ошибке.
- **Образы:** FS, NTFS.
- **Тест-кейсы:** FO-04-01…04.

### 5. `GetNumberOfFiles` (§3.4.5)

```cpp
int __stdcall GetNumberOfFiles(FileHandle fileHandle);
```

- **Назначение, параметры и предусловия:** Считает объекты (файлы и каталоги) в открытом каталоге; рекурсивность и служебные записи не оговорены.
- **Успешный результат и ошибки:** Количество объектов либо -1 для не-каталога и иных ошибок.
- **Образы:** FS.
- **Тест-кейсы:** FO-05-01…04.

### 6. `GetFileDataSize` (§3.4.6)

```cpp
LONGLONG __stdcall GetFileDataSize(FileHandle fileHandle, int streamIndex);
```

- **Назначение, параметры и предусловия:** Размер выбранного потока; fileHandle открыт, индекс существует (0 — основной).
- **Успешный результат и ошибки:** Размер в байтах; при ошибке -1, а не 0.
- **Образы:** FS, NTFS.
- **Тест-кейсы:** FO-06-01…04.

### 7. `GetTimeFileCreate` (§3.4.7)

```cpp
ULONGLONG __stdcall GetTimeFileCreate(FileHandle fileHandle, char *outBuffer = NULL, bool localTime = true, long utcBias = 0);
```

- **Назначение, параметры и предусловия:** Метка создания; открытый объект. NULL разрешён для outBuffer; localTime и utcBias (часы) влияют только на текст; при буфере выделять достаточное место (пример 40 байт, точный максимум Q05).
- **Успешный результат и ошибки:** UTC FILETIME: 100 нс с 1601-01-01; 0 при ошибке. Если метка ФС отсутствует, семантика Q05.
- **Образы:** FS.
- **Тест-кейсы:** FO-07-01…03.

### 8. `GetTimeFileModify` (§3.4.7)

```cpp
ULONGLONG __stdcall GetTimeFileModify(FileHandle fileHandle, char *outBuffer = NULL, bool localTime = true, long utcBias = 0);
```

- **Назначение, параметры и предусловия:** Метка изменения; открытый объект. NULL разрешён для outBuffer; localTime и utcBias (часы) влияют только на текст; при буфере выделять достаточное место (пример 40 байт, точный максимум Q05).
- **Успешный результат и ошибки:** UTC FILETIME: 100 нс с 1601-01-01; 0 при ошибке. Если метка ФС отсутствует, семантика Q05.
- **Образы:** FS.
- **Тест-кейсы:** FO-08-01…03.

### 9. `GetTimeFileAccess` (§3.4.7)

```cpp
ULONGLONG __stdcall GetTimeFileAccess(FileHandle fileHandle, char *outBuffer = NULL, bool localTime = true, long utcBias = 0);
```

- **Назначение, параметры и предусловия:** Метка доступа; открытый объект. NULL разрешён для outBuffer; localTime и utcBias (часы) влияют только на текст; при буфере выделять достаточное место (пример 40 байт, точный максимум Q05).
- **Успешный результат и ошибки:** UTC FILETIME: 100 нс с 1601-01-01; 0 при ошибке. Если метка ФС отсутствует, семантика Q05.
- **Образы:** FS.
- **Тест-кейсы:** FO-09-01…03.

### 10. `GetTimeFileRecordModify` (§3.4.7)

```cpp
ULONGLONG __stdcall GetTimeFileRecordModify(FileHandle fileHandle, char *outBuffer = NULL, bool localTime = true, long utcBias = 0);
```

- **Назначение, параметры и предусловия:** Метка изменения записи; открытый объект. NULL разрешён для outBuffer; localTime и utcBias (часы) влияют только на текст; при буфере выделять достаточное место (пример 40 байт, точный максимум Q05).
- **Успешный результат и ошибки:** UTC FILETIME: 100 нс с 1601-01-01; 0 при ошибке. Если метка ФС отсутствует, семантика Q05.
- **Образы:** FS, NTFS приоритетно.
- **Тест-кейсы:** FO-10-01…03.

### 11. `GetFileStdAttributes` (§3.4.8)

```cpp
bool __stdcall GetFileStdAttributes(FileHandle fileHandle, char *outBuffer);
```

- **Назначение, параметры и предусловия:** Строка флагов; открытый объект, доступный буфер не менее 20 символов; длина и набор флагов зависят от ФС.
- **Успешный результат и ошибки:** true и строка флагов; false и пустая строка при ошибке.
- **Образы:** FS.
- **Тест-кейсы:** FO-11-01…03.

### 12. `GetFileHash` (§3.4.9)

```cpp
bool __stdcall GetFileHash(FileHandle fileHandle, int streamIndex, unsigned int *outBuffer);
```

- **Назначение, параметры и предусловия:** SHA-1 потока, валидные дескриптор/индекс, буфер unsigned int[5] (160 бит). Порядок байтов совместим с AutoExpert.
- **Успешный результат и ошибки:** true и SHA-1; false при ошибке; состояние буфера при ошибке не определено.
- **Образы:** FS, NTFS.
- **Тест-кейсы:** FO-12-01…04.

### 13. `SaveFile` (§3.4.10)

```cpp
bool __stdcall SaveFile(FileHandle fileHandle, int streamIndex, const WCHAR *outFilePath);
```

- **Назначение, параметры и предусловия:** Сохраняет выбранный поток в основной ФС; существующий поток или -1 для всех; временный путь вне образа, валидная UTF-16 строка.
- **Успешный результат и ошибки:** true при успехе, false при ошибке; при -1 основной поток сохраняется под заданным именем, остальные — отдельными файлами с суффиксами имён потоков; копируются create/modify/access.
- **Образы:** FS, NTFS.
- **Тест-кейсы:** FO-13-01…05.

### 14. `SaveFileWithPath` (§3.4.11)

```cpp
bool __stdcall SaveFileWithPath(FileHandle fileHandle, const WCHAR *outPath);
```

- **Назначение, параметры и предусловия:** Сохраняет объект в основной ФС, восстанавливая гостевую структуру каталогов относительно временного outPath.
- **Успешный результат и ошибки:** true либо false; времена файлов копируются, времена создаваемых каталогов соответствуют текущему времени.
- **Образы:** FS, NTFS.
- **Тест-кейсы:** FO-14-01…04.

### 15. `SetFilePosition` (§3.4.12)

```cpp
bool __stdcall SetFilePosition(FileHandle fileHandle, int newStreamIndex, LONGLONG newPosition, OriginEnum newOrigin);
```

- **Назначение, параметры и предусловия:** Устанавливает курсор одного потока. OriginEnum: Begin=0, Current=1, End=2; позиция не обязана быть кратной кластеру.
- **Успешный результат и ошибки:** true при успехе; false иначе; проверяется выход за пределы потока.
- **Образы:** FS, NTFS.
- **Тест-кейсы:** FO-15-01…05.

### 16. `ReadFileData` (§3.4.13)

```cpp
LONGLONG __stdcall ReadFileData(FileHandle fileHandle, LONGLONG bytesToRead, BYTE *dataBuffer);
```

- **Назначение, параметры и предусловия:** Читает байты с текущей позиции; открыт файл, установлен поток и позиция, буфер не меньше запрошенного. После успешного чтения курсор сдвигается на bytesToRead по документации.
- **Успешный результат и ошибки:** Число считанных байт либо READ_ERROR (-1). Тип знаковый LONGLONG.
- **Образы:** FS, NTFS.
- **Тест-кейсы:** FO-16-01…09.

### 17. `CloseFileHandle` (§3.4.14)

```cpp
void __stdcall CloseFileHandle(FileHandle fileHandle);
```

- **Назначение, параметры и предусловия:** Закрытие открытого объекта; зависимые итераторы уже закрыты, RAII снимает владение.
- **Успешный результат и ошибки:** void; поведение для повторного/невалидного закрытия не определено.
- **Образы:** FS.
- **Тест-кейсы:** FO-17-01…03.

## Тест-кейсы

| ID | Функция | Образ | Шаги | Ожидаемый результат | Источник эталона | Тип | Статус |
| --- | --- | --- | --- | --- | --- | --- | --- |
| FO-01-01 | `CreateFileHandle` | FS | Открыть /hello.txt по GuestPath; проверить FileIsDir и GetFileDataSize(h,0). | h != FILE_OBJECT_ERROR; false; 5 байт. | P(/hello.txt).size; M.type, size | позитивный | План |
| FO-01-02 | `CreateFileHandle` | FS | Проверить отсутствие /__missing__ в полном перечне M; вызвать CreateFileHandle(fs,GuestPath(путь)). | FILE_OBJECT_ERROR (-1). | M.paths; §3.4.1 | негативный | План |
| FO-01-03 | `CreateFileHandle` | FS | Открыть /HELLO.TXT; прочитать основной поток с позиции 0, 5 байт. | Действительный h; 5 байт Hello; регистр пути не влияет на результат. | P(/hello.txt).content; §3.4.1 | граничный | План |
| FO-01-04 | `CreateFileHandle` | FS | Открыть /dir1; вызвать FileIsDir(h). | Действительный h; true. | M(/dir1).type; P(/dir1/dir2/nested.txt).path | позитивный | План |
| FO-01-05 | `CreateFileHandle` | FS | Передать строку hello.txt без префикса корня напрямую в Api (без GuestPath); контролировать отсутствие аварии. | Путь нарушает предусловие; точный код не определён, проверить отсутствие аварии. При валидном h — закрыть. | §3.4.1; Q01 | негативный | Blocked: Q01 |
| FO-01-06 | `CreateFileHandle` | FS | Параметризовать /dir with space/file one.txt и /Кириллица/файл.txt; открыть по GuestPath, прочитать весь файл. | Действительный h; соответственно 3 байта One и 12 байт UTF-8 Привет. | P(path).size, content, encoding; M | граничный | План |
| FO-02-01 | `CreateFileHandleByRecordId` | NTFS | Взять M(/hello.txt).record_id; CreateFileHandleByRecordId(fs,id); проверить FileIsDir, размер и чтение. | Валидный полноценный объект; false; 5 байт Hello. | M.record_id; P(/hello.txt).size, content; §3.4.2 | позитивный | Blocked: record ID |
| FO-02-02 | `CreateFileHandleByRecordId` | EXT | Открыть /hello.txt по M.record_id; читать основной поток после позиционирования. | Валидный h; 5 байт Hello; полный путь неизвестен — не требовать его восстановления. | M.record_id, P(/hello.txt); §3.4.2 | позитивный | Blocked: record ID |
| FO-02-03 | `CreateFileHandleByRecordId` | FAT | На каждой ФС передать recordId=0. | FILE_OBJECT_ERROR (-1), открытие по ID не поддержано. | §3.4.2 | негативный | План |
| FO-02-04 | `CreateFileHandleByRecordId` | NTFS, EXT | Вызвать с ID 0 или максимальным ULONGLONG, который независимый перечень подтверждает как отсутствующий; не считать любое число заведомо неверным. | FILE_OBJECT_ERROR (-1); при отсутствии подтверждения ID тест не запускается. | M.record_id / независимый перечень; Q03 | граничный / негативный | Blocked: отсутствующий ID |
| FO-02-05 | `CreateFileHandleByRecordId` | NTFS | Взять record ID /dir1/dir2/nested.txt из M; открыть по ID, вызвать SaveFileWithPath(h,T); проверить выход независимо. | Полноценный объект NTFS: true, T/dir1/dir2/nested.txt; 6 байт Nested, SHA-256 по M. | M.record_id, path, sha256; §3.4.2, §3.4.11 | позитивный | Blocked: record ID/SHA-256 |
| FO-03-01 | `FileIsDir` | FS | Открыть /hello.txt и /dir1 по отдельности; FileIsDir(h). | false для файла, true для каталога. | M.type; P.path | позитивный | План |
| FO-03-02 | `FileIsDir` | FS | Вызвать с FILE_OBJECT_ERROR в изолированной проверке. | false; флаг HasError не гарантирован. | §3.4.3; Q02 | негативный | План |
| FO-03-03 | `FileIsDir` | FS | Открыть корень; FileIsDir(h). | true. | M(/).type; контракт | граничный | План |
| FO-04-01 | `GetNumberOfStreams` | FS | Открыть /hello.txt и вызвать GetNumberOfStreams(h), сопоставить с независимым списком потоков. | 1 для обычного файла с единственным основным потоком, если подтверждено M. | M(/hello.txt).streams | позитивный | Blocked: список потоков |
| FO-04-02 | `GetNumberOfStreams` | FS | Вызвать с FILE_OBJECT_ERROR. | -1. | §3.4.4 | негативный | План |
| FO-04-03 | `GetNumberOfStreams` | FAT, EXT | Открыть /empty.txt и /dir1 отдельно; проверить диапазон и точное число при наличии M. | 0 или 1; точное значение для каждого проверять по M, не предполагать 1 для каталога. | M.streams; Q03; §3.4.4 | граничный | Blocked: число потоков |
| FO-04-04 | `GetNumberOfStreams` | NTFS | Открыть /stream.txt; GetNumberOfStreams(h). | 2 (основной и secret), если M подтверждает состав потоков. | P(/stream.txt).ads; M.streams | позитивный | Blocked: список потоков |
| FO-05-01 | `GetNumberOfFiles` | FS | Открыть /dir1/dir2; GetNumberOfFiles(h). | 1 пользовательский объект nested.txt; точный счёт по M с учётом служебных записей. | P.paths; M.children; Q04 | позитивный | Blocked: правила подсчёта |
| FO-05-02 | `GetNumberOfFiles` | FS | Открыть /hello.txt; вызвать GetNumberOfFiles(h). | -1 (объект не каталог). | §3.4.5 | негативный | План |
| FO-05-03 | `GetNumberOfFiles` | FS | Открыть отдельный пустой каталог с подтверждённым пустым списком M; GetNumberOfFiles(h). | 0 для действительно пустого каталога при согласованной политике служебных записей. | M.children; Q04 | граничный | Blocked: пустой каталог |
| FO-05-04 | `GetNumberOfFiles` | FS | Открыть /; получить GetNumberOfFiles(h). | План: 7 пользовательских элементов, 8 в NTFS; точное значение после учёта служебных объектов M. | P.paths; M.children; Q04 | позитивный | Blocked: полный перечень |
| FO-06-01 | `GetFileDataSize` | FS | Открыть по одному /hello.txt, /small.bin, /multi_cluster.bin; GetFileDataSize(h,0). | 5, 100, 200000 байт соответственно. | P(path).size; M.size | позитивный | План |
| FO-06-02 | `GetFileDataSize` | FS | На /hello.txt вызвать GetFileDataSize(h,k), где k — число потоков по M (первый недопустимый индекс); отдельно k=-1. | -1. | M.streams; §3.4.6 | негативный | Blocked: список потоков |
| FO-06-03 | `GetFileDataSize` | FS | Открыть /empty.txt с подтверждённым основным потоком 0; GetFileDataSize(h,0). | 0 байт. | P(/empty.txt).size; M.streams; Q03 | граничный | Blocked: наличие основного потока |
| FO-06-04 | `GetFileDataSize` | NTFS | Открыть /stream.txt, основной индекс 0 и подтверждённый M индекс secret; запросить GetFileDataSize. | 5 и 10 байт. | P(/stream.txt).size, ads.size; M.streams | позитивный | Blocked: индекс ADS |
| FO-07-01 | `GetTimeFileCreate` | FS | Открыть /hello.txt; GetTimeFileCreate(h,NULL,false,0). | FILETIME из M.timestamps.create, с точностью/округлением конкретной ФС. | M.timestamps.create; Q05 | позитивный | Blocked: метка и точность |
| FO-07-02 | `GetTimeFileCreate` | FS | GetTimeFileCreate(FILE_OBJECT_ERROR,NULL,false,0). | 0 при ошибке. | §3.4.7 | негативный | План |
| FO-07-03 | `GetTimeFileCreate` | FS | Для одного h вызвать GetTimeFileCreate с NULL и режимами (false,0), (false,5), (true,0). | Все числовые результаты равны эталонному UTC FILETIME; текстовое представление проверять отдельно после определения формата/размера буфера. | M.timestamps.create; §3.4.7; Q05 | граничный | Blocked: метка/точность |
| FO-08-01 | `GetTimeFileModify` | FS | Открыть /hello.txt; GetTimeFileModify(h,NULL,false,0). | FILETIME из M.timestamps.modify, с точностью/округлением конкретной ФС. Плановое mtime: 2024-01-01T00:00:00Z. | M.timestamps.modify; Q05 | позитивный | Blocked: метка и точность |
| FO-08-02 | `GetTimeFileModify` | FS | GetTimeFileModify(FILE_OBJECT_ERROR,NULL,false,0). | 0 при ошибке. | §3.4.7 | негативный | План |
| FO-08-03 | `GetTimeFileModify` | FS | Для одного h вызвать GetTimeFileModify с NULL и режимами (false,0), (false,5), (true,0). | Все числовые результаты равны эталонному UTC FILETIME; текстовое представление проверять отдельно после определения формата/размера буфера. | M.timestamps.modify; §3.4.7; Q05 | граничный | Blocked: метка/точность |
| FO-09-01 | `GetTimeFileAccess` | FS | Открыть /hello.txt; GetTimeFileAccess(h,NULL,false,0). | FILETIME из M.timestamps.access, с точностью/округлением конкретной ФС. | M.timestamps.access; Q05 | позитивный | Blocked: метка и точность |
| FO-09-02 | `GetTimeFileAccess` | FS | GetTimeFileAccess(FILE_OBJECT_ERROR,NULL,false,0). | 0 при ошибке. | §3.4.7 | негативный | План |
| FO-09-03 | `GetTimeFileAccess` | FS | Для одного h вызвать GetTimeFileAccess с NULL и режимами (false,0), (false,5), (true,0). | Все числовые результаты равны эталонному UTC FILETIME; текстовое представление проверять отдельно после определения формата/размера буфера. | M.timestamps.access; §3.4.7; Q05 | граничный | Blocked: метка/точность |
| FO-10-01 | `GetTimeFileRecordModify` | FS (NTFS приоритетно) | Открыть /hello.txt; GetTimeFileRecordModify(h,NULL,false,0). | FILETIME из M.timestamps.record_modify, с точностью/округлением конкретной ФС. | M.timestamps.record_modify; Q05 | позитивный | Blocked: метка и точность |
| FO-10-02 | `GetTimeFileRecordModify` | FS (NTFS приоритетно) | GetTimeFileRecordModify(FILE_OBJECT_ERROR,NULL,false,0). | 0 при ошибке. | §3.4.7 | негативный | План |
| FO-10-03 | `GetTimeFileRecordModify` | FS (NTFS приоритетно) | Для одного h вызвать GetTimeFileRecordModify с NULL и режимами (false,0), (false,5), (true,0). | Все числовые результаты равны эталонному UTC FILETIME; текстовое представление проверять отдельно после определения формата/размера буфера. | M.timestamps.record_modify; §3.4.7; Q05 | граничный | Blocked: метка/точность |
| FO-11-01 | `GetFileStdAttributes` | FS | Открыть /hello.txt; выделить буфер достаточной ёмкости (не менее 20 char) и защитную область; GetFileStdAttributes(h,buf). | true, NUL, флаги совпадают с M по согласованному формату, защитная область цела. | M.attributes; Q06 | позитивный | Blocked: атрибуты/формат |
| FO-11-02 | `GetFileStdAttributes` | FS | Заполнить буфер маркером и вызвать GetFileStdAttributes(FILE_OBJECT_ERROR,buf). | false, buf[0] == NUL, защитная область цела. | §3.4.8 | негативный | План |
| FO-11-03 | `GetFileStdAttributes` | FS | Повторить для /dir1 с достаточным буфером; проверить флаги каталога. | true, флаги M, NUL и сохранность защиты буфера. | M(/dir1).attributes; Q06 | граничный | Blocked: атрибуты/формат |
| FO-12-01 | `GetFileHash` | FS | Открыть /hello.txt и /multi_cluster.bin, отдельно GetFileHash(h,0,out) с массивом unsigned int[5]; преобразовать в hex по согласованному порядку слов/байтов. | true, ровно SHA-1 основного потока по M; не использовать хеш DLL как эталон. | M.sha1; Q07 | позитивный | Blocked: SHA-1/порядок байтов |
| FO-12-02 | `GetFileHash` | FS | GetFileHash(h,k,out) для /hello.txt, k — первый недопустимый индекс по M; выделить 5 слов. | false; содержимое out не определено. | M.streams; §3.4.9 | негативный | Blocked: список потоков |
| FO-12-03 | `GetFileHash` | FS | Открыть /empty.txt; GetFileHash(h,0,out). | true, SHA-1 пустого основного потока из M. | M(/empty.txt).sha1; Q07 | граничный | Blocked: SHA-1/формат |
| FO-12-04 | `GetFileHash` | NTFS | Открыть /stream.txt; GetFileHash для индекса secret из M. | true, SHA-1 ADS из M; отдельно от основного потока. | M.streams.secret.sha1; Q07 | позитивный | Blocked: SHA-1/ADS |
| FO-13-01 | `SaveFile` | FS | Открыть /hello.txt; SaveFile(h,0,T/hello.txt); прочитать выход независимо от DLL, вычислить SHA-256, проверить доступные create/modify/access. | true; 5 байт Hello; SHA-256 и файловые метки равны M с учётом ФС назначения. | P.size, content; M.sha256, timestamps | позитивный | Blocked: SHA-256/метки |
| FO-13-02 | `SaveFile` | FS | Открыть /hello.txt; SaveFile(h,k,T/out) с первым недопустимым индексом по M (k не равен -1). | false; частичный результат при ошибке не регламентирован. | M.streams; §3.4.10; Q08 | негативный | Blocked: список потоков |
| FO-13-03 | `SaveFile` | NTFS | Открыть /stream.txt; SaveFile(h,-1,T/stream.txt). Проверить оба файла независимым чтением. | true; stream.txt (5 байт Hello) и stream.txt.secret (10 байт SecretData); оба SHA-256 по M. | P(/stream.txt).ads; M.streams.sha256 | граничный | Blocked: SHA-256/ADS |
| FO-13-04 | `SaveFile` | FS | Открыть /empty.txt; SaveFile(h,0,T/empty.txt); независимо прочитать выход. | true; 0 байт; SHA-256 пустого потока по M; метки по M. | P.size; M.sha256, timestamps | граничный | Blocked: SHA-256/метки |
| FO-13-05 | `SaveFile` | FS | h=Open(/hello.txt); создать обычный файл T/parent; вызвать SaveFile(h,0,T/parent/out.txt). | false; выходной путь недоступен; исходный образ не изменён. | §3.4.10; ОС | негативный | План |
| FO-14-01 | `SaveFileWithPath` | FS | Открыть /dir1/dir2/nested.txt; SaveFileWithPath(h,T); независимо прочитать T/dir1/dir2/nested.txt. | true; восстановлены каталоги и файл (6 байт Nested), SHA-256 и метки файла из M. | P.path, size, content; M.sha256, timestamps | позитивный | Blocked: SHA-256/метки |
| FO-14-02 | `SaveFileWithPath` | FS | Вызвать SaveFileWithPath(FILE_OBJECT_ERROR,T). | false. | §3.4.11 | негативный | План |
| FO-14-03 | `SaveFileWithPath` | FS | Открыть /dir1; SaveFileWithPath(h,T); проверить дерево относительно T, сравнить SHA-256 всех сохранённых файлов с M. | При подтверждённом рекурсивном сохранении: T/dir1/dir2/nested.txt (6 байт Nested), SHA-256 по M; метки каталогов не сравнивать с гостевыми. | M.children, sha256; Q08 | граничный | Blocked: Q08/манифест |
| FO-14-04 | `SaveFileWithPath` | FS | Отдельно сохранить /dir with space/file one.txt и /Кириллица/файл.txt в разные T; проверить сохранённые пути и байты. | true; соответствующие вложенные пути без искажений; 3 и 12 байт; SHA-256 по M. | P.path,size,content; M.sha256 | граничный | Blocked: SHA-256 |
| FO-15-01 | `SetFilePosition` | FS | h=Open(/hello.txt); SetFilePosition(h,0,2,Begin); ReadFileData(h,1,buf); SetFilePosition(h,0,1,Current); ReadFileData(h,1,buf). На новом h2: SetFilePosition(h2,0,-1,End); ReadFileData(h2,1,buf). | Все позиционирования true; три чтения по 1 байту: l, o, o. | P(/hello.txt).content; §3.4.12–13 | позитивный | План |
| FO-15-02 | `SetFilePosition` | FS | Для /hello.txt на отдельных h передать Begin,-1 и Begin,6; не продолжать чтение с неизвестного курсора. | false для каждого выхода за границы. | P.size=5; §3.4.12; Q09 | негативный | План |
| FO-15-03 | `SetFilePosition` | FS | Установить Begin,5 для /hello.txt; отдельно Begin,0 для /empty.txt. | Граница EOF и пустой поток: код результата не определён; только безопасность (Q09). | P.size; Q09 | граничный | Blocked: Q09 |
| FO-15-04 | `SetFilePosition` | FS | Для /multi_cluster.bin взять кластер C из M, если 1<=C<200000; установить Begin,C-1 и прочитать 2 байта. | true; r=2; байты B(/multi_cluster.bin,C-1,2). | M.cluster_size; P.content_rule | граничный | Blocked: размер кластера |
| FO-15-05 | `SetFilePosition` | FS | Для /hello.txt установить индекс потока M.streams.count, Begin,0. | false. | M.streams; §3.4.12 | негативный | Blocked: список потоков |
| FO-16-01 | `ReadFileData` | FS | h=Open(/hello.txt); SetFilePosition(h,0,0,Begin); ReadFileData(h,2,b); ReadFileData(h,3,b). | r1=2, He; r2=3, llo. Вторая порция без повторного позиционирования. | P(/hello.txt).content | позитивный | План |
| FO-16-02 | `ReadFileData` | FS | ReadFileData(FILE_OBJECT_ERROR,1,buf) с буфером на 1 байт и защитной областью. | READ_ERROR (-1); защитная область неизменна. | §3.4.13 | негативный | План |
| FO-16-03 | `ReadFileData` | FS | h=Open(/hello.txt); SetFilePosition(h,0,4,Begin); запросить 4 байта в буфер на 4 байта с защитной областью. | Допустимый безопасный результат до уточнения: READ_ERROR или r от 0 до 1; при r=1 байт o; защита цела. Не читать больше остатка. | P.size=5, B(path,4,1); Q09 | граничный | Blocked: Q09 |
| FO-16-04 | `ReadFileData` | FS | h=Open(/hello.txt); SetFilePosition(h,0,0,Begin); прочитать ровно 5 байт. | r=5, байты Hello. | P.size,content; M | позитивный | План |
| FO-16-05 | `ReadFileData` | FS | h=Open(/small.bin); SetFilePosition(h,0,7,Begin); прочитать 5 байт. | r=5; [52,59,66,73,80] (B(path,7,5)). | P(/small.bin).content_rule | позитивный | План |
| FO-16-06 | `ReadFileData` | FS | h=Open(/multi_cluster.bin); позиция 0; читать кусками до 4096 байт, последний запрос равен остатку, общий объём 200000. | Каждое чтение возвращает запрошенный размер; конкатенация ровно 200000 байт по формуле; защита каждого буфера цела. | P.size,content_rule; M.size | позитивный | План |
| FO-16-07 | `ReadFileData` | FS | Открыть /empty.txt, подготовить поток по Q09; запросить 1 байт в валидный буфер. | Документированный READ_ERROR либо ноль; до уточнения отсутствие аварии и r не больше остатка (0). | P.size=0; Q09 | граничный | Blocked: Q09 |
| FO-16-08 | `ReadFileData` | FS | Открыть /hello.txt; позиция 0; ReadFileData(h,0,buf) с валидным буфером. | READ_ERROR либо 0, если успех; не изменять данные за пределом запроса; точный контракт Q09. | §3.4.13; Q09 | граничный | Blocked: Q09 |
| FO-16-09 | `ReadFileData` | NTFS | Открыть /stream.txt; SetFilePosition(h,index(secret),0,Begin); ReadFileData(h,10,buf). | true при позиционировании; r=10, SecretData. | P.ads.content,size; M.streams | позитивный | Blocked: индекс ADS |
| FO-17-01 | `CloseFileHandle` | FS | Открыть /hello.txt; закрыть h один раз и снять владение RAII; открыть заново h2, прочитать 5 байт, закрыть. | Повторное открытие и чтение Hello; числовой дескриптор может переиспользоваться. | P.content; §3.4.14 | позитивный | План |
| FO-17-02 | `CloseFileHandle` | FS | В отдельном процессе вызвать CloseFileHandle(FILE_OBJECT_ERROR). | Отсутствие аварии; void, код ошибки не определён. | Q10 | негативный | Blocked: Q10 |
| FO-17-03 | `CloseFileHandle` | FS | В отдельном процессе закрыть h один раз, снять владение, повторить CloseFileHandle без иных открытий. | Отсутствие аварии; семантика повторного вызова не определена. | Q10 | граничный | Blocked: Q10 |

## Интеграционные сценарии

| ID | Образы | Шаги | Ожидаемый результат | Источник эталона | Статус |
| --- | --- | --- | --- | --- | --- |
| FO-I01 | fs_fat32.img, fs_ext4.img, fs_ntfs.img | Открыть /multi_cluster.bin → FileIsDir → GetFileDataSize(h,0) → SetFilePosition(h,0,0,Begin) → ReadFileData частями → GetFileHash(h,0,out) → CloseFileHandle. | Тип файл, 200000 байт по формуле; SHA-1 в out равен M.sha1. После закрытия повторное открытие успешно. | P.size, content_rule; M.sha1; Q07 | Blocked: SHA-1/формат |
| FO-I02 | fs_fat32.img, fs_ext4.img, fs_ntfs.img | Открыть /hello.txt → SaveFile(h,0,T/plain.txt); открыть /dir1/dir2/nested.txt → SaveFileWithPath(h2,T); закрыть оба объекта; проверить выход обычным файловым API. | T/plain.txt (5 байт Hello), T/dir1/dir2/nested.txt (6 байт Nested); оба true, SHA-256 и доступные метки по M; временный каталог очищен. | P.path,size,content; M.sha256,timestamps | Blocked: SHA-256/метки |
| FO-I03 | fs_ntfs.img, fs_ext2.img, fs_ext3.img, fs_ext4.img; fs_fat12/16/32.img, fs_exfat.img | На NTFS/EXT открыть /hello.txt по record ID из M, проверить размер и прочитать поток 0; на FAT/exFAT вызвать открытие по ID 0; закрыть успешные h. | NTFS/EXT: валидный h и 5 байт Hello; у EXT путь неизвестен. FAT/exFAT: FILE_OBJECT_ERROR (-1). | M.record_id; P.size,content; §3.4.2 | Blocked: record ID (NTFS/EXT); План (FAT/exFAT) |

## Сравнение временных меток по файловым системам (FO-07–FO-10, FO-13–FO-14)

Сравнивать доступные метки с фактическим значением из M в UTC, переведённым в FILETIME (100-нс интервалы с 1601-01-01 UTC). Учитывать точность и правило округления конкретной ФС. При отсутствии метки или неизвестной точности — Blocked (Q05). Для сохранённых файлов учитывать точность ФС назначения; метки созданных каталогов не сравнивать с гостевыми.

## Особенности проверок

- Повторное открытие после закрытия проверяет жизненный цикл, но не отсутствие утечек (Q10).
- При чтении выделять буфер не меньше запрошенного размера; проверять защитную область и число считанных байт. Сдвиг курсора при частичном чтении не уточнён (Q09).
- Формат SHA-1 в `DataAccessLibraryTests.cpp`: пять 32-битных слов, `%08X`; порядок байтов — Q07.
