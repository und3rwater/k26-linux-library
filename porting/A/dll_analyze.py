"""
Анализ Windows-DLL без исходников: какие функции Windows она импортирует
и какие коды IOCTL/FSCTL передаёт в DeviceIoControl.

Выводит ТОЛЬКО имена Windows API и коды IOCTL — без кода библиотеки,
поэтому результат можно обсуждать и заносить в таблицу.

Установка:  pip install pefile capstone
Запуск:     python dll_analyze.py DataAccessLib.dll
"""
import sys
from collections import Counter

try:
    import pefile
except ImportError:
    sys.exit("Нужен pefile:  pip install pefile capstone")

# Интересующие группы функций Windows
GROUPS = {
    "Файлы и устройства: открытие/закрытие": [
        "CreateFileA", "CreateFileW", "CreateFile2", "OpenFile", "CloseHandle", "DuplicateHandle"],
    "Чтение/запись": [
        "ReadFile", "ReadFileEx", "WriteFile", "WriteFileEx", "FlushFileBuffers",
        "GetOverlappedResult", "CancelIo", "CancelIoEx"],
    "Позиционирование и размер": [
        "SetFilePointer", "SetFilePointerEx", "GetFileSize", "GetFileSizeEx",
        "SetEndOfFile", "GetFileInformationByHandle", "GetFileInformationByHandleEx",
        "GetFileType", "GetFileAttributesA", "GetFileAttributesW", "GetFileAttributesExW"],
    "Управление устройствами (IOCTL)": ["DeviceIoControl"],
    "Тома и диски": [
        "GetLogicalDrives", "GetLogicalDriveStringsA", "GetLogicalDriveStringsW",
        "GetDriveTypeA", "GetDriveTypeW", "GetDiskFreeSpaceA", "GetDiskFreeSpaceW",
        "GetDiskFreeSpaceExA", "GetDiskFreeSpaceExW", "GetVolumeInformationA",
        "GetVolumeInformationW", "FindFirstVolumeW", "FindNextVolumeW", "FindVolumeClose",
        "GetVolumePathNameW", "GetVolumeNameForVolumeMountPointW", "QueryDosDeviceA",
        "QueryDosDeviceW", "DefineDosDeviceW"],
    "Поиск файлов в каталогах": [
        "FindFirstFileA", "FindFirstFileW", "FindFirstFileExW", "FindNextFileA",
        "FindNextFileW", "FindClose", "CreateDirectoryA", "CreateDirectoryW",
        "DeleteFileA", "DeleteFileW", "MoveFileA", "MoveFileW", "MoveFileExW"],
    "Отображение файлов в память": [
        "CreateFileMappingA", "CreateFileMappingW", "MapViewOfFile", "MapViewOfFileEx",
        "UnmapViewOfFile"],
    "Ошибки": ["GetLastError", "SetLastError", "FormatMessageA", "FormatMessageW"],
    "Строки и кодировки": ["MultiByteToWideChar", "WideCharToMultiByte", "GetACP", "GetOEMCP"],
    "Потоки и синхронизация": [
        "CreateThread", "WaitForSingleObject", "WaitForMultipleObjects", "CreateEventA",
        "CreateEventW", "SetEvent", "ResetEvent", "CreateMutexA", "CreateMutexW",
        "ReleaseMutex", "InitializeCriticalSection", "InitializeCriticalSectionAndSpinCount",
        "EnterCriticalSection", "LeaveCriticalSection", "DeleteCriticalSection"],
    "Загрузка библиотек": [
        "LoadLibraryA", "LoadLibraryW", "LoadLibraryExA", "LoadLibraryExW",
        "GetProcAddress", "FreeLibrary", "GetModuleHandleA", "GetModuleHandleW"],
    "Права и привилегии": [
        "OpenProcessToken", "AdjustTokenPrivileges", "LookupPrivilegeValueA",
        "LookupPrivilegeValueW", "IsUserAnAdmin", "CheckTokenMembership"],
    "Настройка доступа к устройствам (SetupAPI/CfgMgr)": [
        "SetupDiGetClassDevsA", "SetupDiGetClassDevsW", "SetupDiEnumDeviceInterfaces",
        "SetupDiGetDeviceInterfaceDetailA", "SetupDiGetDeviceInterfaceDetailW",
        "SetupDiDestroyDeviceInfoList", "SetupDiEnumDeviceInfo",
        "SetupDiGetDeviceRegistryPropertyW"],
    "Реестр": [
        "RegOpenKeyExA", "RegOpenKeyExW", "RegQueryValueExA", "RegQueryValueExW", "RegCloseKey"],
}

# Известные коды IOCTL/FSCTL (значения из заголовков winioctl.h)
IOCTLS = {
    0x00070000: "IOCTL_DISK_GET_DRIVE_GEOMETRY",
    0x000700A0: "IOCTL_DISK_GET_DRIVE_GEOMETRY_EX",
    0x0007405C: "IOCTL_DISK_GET_LENGTH_INFO",
    0x00070048: "IOCTL_DISK_GET_PARTITION_INFO_EX",
    0x00074004: "IOCTL_DISK_GET_PARTITION_INFO",
    0x00070050: "IOCTL_DISK_GET_DRIVE_LAYOUT_EX",
    0x0007400C: "IOCTL_DISK_GET_DRIVE_LAYOUT",
    0x00070024: "IOCTL_DISK_IS_WRITABLE",
    0x00070140: "IOCTL_DISK_UPDATE_PROPERTIES",
    0x000700F0: "IOCTL_DISK_GET_DISK_ATTRIBUTES",
    0x00070C00: "IOCTL_DISK_GET_MEDIA_TYPES",
    0x0007C054: "IOCTL_DISK_SET_DRIVE_LAYOUT_EX",
    0x0007C044: "IOCTL_DISK_SET_PARTITION_INFO_EX",
    0x002D1400: "IOCTL_STORAGE_QUERY_PROPERTY",
    0x002D1080: "IOCTL_STORAGE_GET_DEVICE_NUMBER",
    0x002D4800: "IOCTL_STORAGE_CHECK_VERIFY",
    0x002D0800: "IOCTL_STORAGE_CHECK_VERIFY2",
    0x002D0C00: "IOCTL_STORAGE_GET_MEDIA_TYPES",
    0x002D0C04: "IOCTL_STORAGE_GET_MEDIA_TYPES_EX",
    0x002D4808: "IOCTL_STORAGE_EJECT_MEDIA",
    0x002D4804: "IOCTL_STORAGE_MEDIA_REMOVAL",
    0x00560000: "IOCTL_VOLUME_GET_VOLUME_DISK_EXTENTS",
    0x00090018: "FSCTL_LOCK_VOLUME",
    0x0009001C: "FSCTL_UNLOCK_VOLUME",
    0x00090020: "FSCTL_DISMOUNT_VOLUME",
    0x00090028: "FSCTL_IS_VOLUME_MOUNTED",
    0x00090083: "FSCTL_ALLOW_EXTENDED_DASD_IO",
    0x00090064: "FSCTL_GET_NTFS_VOLUME_DATA",
    0x0009006F: "FSCTL_GET_VOLUME_BITMAP",
    0x00090073: "FSCTL_GET_RETRIEVAL_POINTERS",
    0x00090068: "FSCTL_GET_NTFS_FILE_RECORD",
    0x000900C4: "FSCTL_SET_SPARSE",
    0x000940CF: "FSCTL_QUERY_ALLOCATED_RANGES",
}


def main(path):
    pe = pefile.PE(path)
    is64 = pe.FILE_HEADER.Machine == 0x8664

    # 1. Таблица импорта
    imports = {}          # имя функции -> DLL
    iat = {}              # адрес ячейки импорта -> имя функции
    for entry in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
        dll = entry.dll.decode(errors="replace")
        for imp in entry.imports:
            name = imp.name.decode(errors="replace") if imp.name else f"ordinal_{imp.ordinal}"
            imports[name] = dll
            iat[imp.address] = name
    for entry in getattr(pe, "DIRECTORY_ENTRY_DELAY_IMPORT", []):
        dll = entry.dll.decode(errors="replace") + " (delay)"
        for imp in entry.imports:
            name = imp.name.decode(errors="replace") if imp.name else f"ordinal_{imp.ordinal}"
            imports[name] = dll

    print(f"Файл: {path}")
    print(f"Разрядность: {'64' if is64 else '32'} бит")
    print(f"Импортируемых DLL: {len(set(imports.values()))}, функций: {len(imports)}")
    print("Импортируемые DLL:", ", ".join(sorted(set(imports.values()))))

    print("\n=== 1. Импортируемые функции Windows по группам ===")
    known = set()
    for group, names in GROUPS.items():
        found = [n for n in names if n in imports]
        known.update(found)
        if found:
            print(f"\n[{group}]")
            for n in found:
                print(f"  {n:40s} ({imports[n]})")

    other = sorted(n for n in imports if n not in known)
    print(f"\n[Остальные импорты: {len(other)} шт.]")
    for n in other:
        print(f"  {n:40s} ({imports[n]})")

    # 2. Строки с путями к устройствам (только счётчики и шаблоны)
    data = bytes(pe.__data__)
    print("\n=== 2. Шаблоны путей к устройствам в DLL ===")
    for pat in ["\\\\.\\PhysicalDrive", "\\\\.\\", "\\\\?\\", "PhysicalDrive", "GLOBALROOT", "Harddisk"]:
        a = data.count(pat.encode("ascii"))
        w = data.count(pat.encode("utf-16-le"))
        if a or w:
            print(f"  {pat!r:28s} ASCII: {a}, UTF-16: {w}")

    # 3. Коды IOCTL
    print("\n=== 3. Коды IOCTL/FSCTL ===")
    if "DeviceIoControl" not in imports:
        print("  DeviceIoControl не импортируется — IOCTL, скорее всего, не используются.")
        return
    try:
        import capstone
        exact = find_ioctls_disasm(pe, iat, is64, capstone)
        if exact is not None:
            print("Точный поиск (дизассемблирование: код, передаваемый в DeviceIoControl):")
            if exact:
                for code, cnt in sorted(exact.items()):
                    name = IOCTLS.get(code, "неизвестный код — расшифровать вручную")
                    print(f"  0x{code:08X}  {name:42s} вызовов: {cnt}")
            else:
                print("  Константы не найдены (код может вычисляться — нужен ручной разбор).")
            return
    except ImportError:
        print("  (capstone не установлен — выполняю приблизительный поиск по байтам)")
    # Приблизительный поиск
    print("Приблизительный поиск (совпадения байт; возможны ложные срабатывания):")
    for code, name in sorted(IOCTLS.items()):
        cnt = data.count(code.to_bytes(4, "little"))
        if cnt:
            print(f"  0x{code:08X}  {name:42s} совпадений: {cnt}")


def find_ioctls_disasm(pe, iat, is64, capstone):
    """Ищет вызовы DeviceIoControl и константу во 2-м аргументе
    (x64: регистр EDX/RDX, x86: второй push)."""
    dic_slots = {a for a, n in iat.items() if n == "DeviceIoControl"}
    if not dic_slots:
        return None
    base = pe.OPTIONAL_HEADER.ImageBase
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64 if is64 else capstone.CS_MODE_32)
    md.detail = True
    from capstone import x86
    result = Counter()
    # Регистры, куда может попасть адрес DeviceIoControl (call rax/rbx/...)
    for sec in pe.sections:
        if not sec.Characteristics & 0x20000000:   # только исполняемые секции
            continue
        code = sec.get_data()
        va = base + sec.VirtualAddress
        insns = list(md.disasm(code, va))
        reg_holds_dic = {}
        for i, ins in enumerate(insns):
            target = None
            if ins.mnemonic in ("ret", "int3"):
                reg_holds_dic.clear()
            # регистр перезаписан другим значением — забываем
            if (ins.mnemonic in ("mov", "lea", "xor", "pop", "movzx", "add", "sub")
                    and ins.operands and ins.operands[0].type == x86.X86_OP_REG):
                reg_holds_dic.pop(ins.operands[0].reg, None)
            # mov reg, [rip+X] с загрузкой адреса DeviceIoControl в регистр
            if ins.mnemonic == "mov" and len(ins.operands) == 2 and ins.operands[1].type == x86.X86_OP_MEM:
                m = ins.operands[1].mem
                addr = (ins.address + ins.size + m.disp) if (is64 and m.base == x86.X86_REG_RIP) else (m.disp if m.base == 0 else None)
                if addr in dic_slots and ins.operands[0].type == x86.X86_OP_REG:
                    reg_holds_dic[ins.operands[0].reg] = True
            if ins.mnemonic == "call" and ins.operands:
                op = ins.operands[0]
                if op.type == x86.X86_OP_MEM:
                    m = op.mem
                    target = (ins.address + ins.size + m.disp) if (is64 and m.base == x86.X86_REG_RIP) else (m.disp if m.base == 0 else None)
                    is_dic = target in dic_slots
                elif op.type == x86.X86_OP_REG:
                    is_dic = reg_holds_dic.get(op.reg, False)
                else:
                    is_dic = False
                if is_dic:
                    code_val = second_arg(insns, i, is64, x86)
                    result[code_val if code_val is not None else -1] += 1
    unknown = result.pop(-1, 0)
    if unknown:
        print(f"  (вызовов, где код вычисляется или передаётся из переменной: {unknown})")
    return dict(result)


def second_arg(insns, idx, is64, x86):
    """Ищет назад до 40 инструкций константу 2-го аргумента."""
    pushes = 0
    for j in range(idx - 1, max(idx - 40, -1), -1):
        ins = insns[j]
        if ins.mnemonic in ("call", "ret", "jmp"):
            break
        if is64:
            if ins.mnemonic == "mov" and len(ins.operands) == 2:
                d, s = ins.operands
                if d.type == x86.X86_OP_REG and d.reg in (x86.X86_REG_EDX, x86.X86_REG_RDX):
                    return s.imm & 0xFFFFFFFF if s.type == x86.X86_OP_IMM else None
        else:
            if ins.mnemonic == "push":
                pushes += 1
                if pushes == 2:
                    op = ins.operands[0]
                    return op.imm & 0xFFFFFFFF if op.type == x86.X86_OP_IMM else None
    return None


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("Использование: python dll_analyze.py <файл.dll>")
    main(sys.argv[1])
