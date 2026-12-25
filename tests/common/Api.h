#pragma once
#include <cstdint>
#include <cstddef>
#include <filesystem>
#include <string>
#include <string_view>
#ifdef _WIN32
#define DAL_CALL __stdcall
#else
#define DAL_CALL
#endif
namespace dal {

typedef int StorageHandle;
typedef int StorageIteratorHandle;
typedef int FileSystemHandle;
typedef int ClusterIteratorHandle;
typedef int FileHandle;
typedef int DirectoryIteratorHandle;
const StorageHandle STORAGE_ERROR = -1;
const int CUSTOM_SIGNATURE_ERROR = -1;
const FileSystemHandle FILESYSTEM_ERROR = -1;
const ClusterIteratorHandle CLUSTER_ITERATOR_ERROR = -1;
const FileHandle FILE_OBJECT_ERROR = -1;
const DirectoryIteratorHandle DIRECTORY_ITERATOR_ERROR = -1;
const int FILENAME_ERROR = -1;
const std::int64_t READ_ERROR = -1;
enum class FileSystemTypeEnum : int
{
	NTFS 	= 0,
	FAT12 = 1,
	FAT16 = 2,
	FAT32 = 3,
	exFAT = 4,
	Ext2 	= 5,
	Ext3 	= 6,
	Ext4 	= 7,
	DFS 	= 12,
	MBR = 28,
	PMBR = 202,
	EMBR = 203,
	GPT = 29,
	GPT_4K = 205,
	PTFS = 204,
	FS_Custom 	= 35,
	FS_None	 		= 36,
	Encrypted   = 400,
	FS_Error 		= 37,
	FS_Debug 		= 38,
	VMDK        = 100,
	VDI	        = 101,
	VHD	        = 102,
	VHDX        = 103,
	QEMU        = 104,
	HDD         = 105,
	TAR         = 506
};
enum class OriginEnum : int
{
	Begin = 0,
	Current = 1,
	End = 2
};
enum class DirectoryIteratorMode : int
{
	All,
	FileOnly,
	DirOnly,
	Ordered
};
const unsigned int MinOffsetIncrement = 64;
const std::uint32_t DefaultSectorSize = 512;
const std::uint32_t SectorSize_4K = 4096;
const std::uint64_t MinPartitionWarningSize = 0x200000;
enum class StorageType : int
{
	LogicalDrive = 0,
	PhysicalDrive = 1,
	ImageFile = 2,
	DataStream = 3,
	DirectoryFile = 4,
	RAIDx = 5,
	VMDK = 6,
	VDI = 7,
	VHD = 10,
	VHDX = 12,
	QEMU = 14,
	HDD = 16,
	ErrorType = -1,
	UnknownType = -2
};
enum class OpenStorageMode : int
{
	Logical = 0,
	Physical = 1,
	Image = 2,
	Directory = 3,
	Raid = 4,
	VMDK = 5,
	VDI = 6,
	VHD = 7,
	VHDX = 8,
	QEMU = 9,
	HDD = 10,
	Unknown = -1
};
enum class SmartStatus : int
{
	Ok,
	Critical,
	PastThreshold,
	Error,
	Unknown
};
typedef struct
{
	bool Error;
	char Device[24];
	char ProductId[48];
	char Serial[48];
	std::uint64_t Size;
} PhysicalDriveInfoStruct, *PPhysicalDriveInfoStruct;
typedef struct
{
	int PartIndex;
	FileSystemTypeEnum RecognizedType;
	unsigned char RawType;
	std::uint64_t FirstSector;
	std::uint64_t LastSector;
	std::uint64_t SizeInSectors;
	unsigned char TypeGuid[16];
	unsigned char PartGuid[16];
	std::uint64_t Flags;
	char16_t Name[36];
} PartitionInfoStruct, *PPartitionInfoStruct;
typedef struct
{
	bool Error;
	char Label[48];
	char Serial[24];
	std::uint64_t TotalSize;
	std::uint64_t UsedSize;
} VolumeInfoStruct, *PVolumeInfoStruct;

typedef bool	(DAL_CALL * PHasError)();
typedef FileHandle (DAL_CALL *PCreateFileHandleEx)(FileSystemHandle fileSystemHandle, std::uint64_t recordId, const char16_t *fullPath);
typedef bool (DAL_CALL *PFileIsAllocated)(FileHandle fileHandle);
typedef int (DAL_CALL *PGetFileDataStreamNameW)(FileHandle fileHandle, int streamIndex, char16_t *outStreamName);
typedef std::int64_t (DAL_CALL *PGetFilePositionAbsoluteOffset)(FileHandle fileHandle);
typedef std::uint32_t (DAL_CALL *PGetFileRecord)(FileHandle fileHandle, std::uint8_t *dataBuffer);
typedef std::int64_t (DAL_CALL *PGetDecodedDataSize)(FileHandle fileHandle, int streamIndex);
typedef std::int64_t (DAL_CALL *PReadDecodedData)(FileHandle fileHandle, int streamIndex, const std::uint32_t bufferSize, char16_t *dataBuffer);
typedef bool (DAL_CALL *PDirFileIsAllocated)(DirectoryIteratorHandle dirHandle);
typedef std::int64_t (DAL_CALL *PDirGetFileDataSize)(DirectoryIteratorHandle dirHandle);
typedef std::int64_t (DAL_CALL *PDirGetFileRecordId)(DirectoryIteratorHandle dirHandle);
typedef std::uint64_t (DAL_CALL *PDirGetTimeFileCreate)(DirectoryIteratorHandle dirHandle, char *outBuffer, bool localTime, std::int32_t utcBias);
typedef std::uint64_t (DAL_CALL *PDirGetTimeFileModify)(DirectoryIteratorHandle dirHandle, char *outBuffer, bool localTime, std::int32_t utcBias);
typedef std::uint64_t (DAL_CALL *PDirGetTimeFileAccess)(DirectoryIteratorHandle dirHandle, char *outBuffer, bool localTime, std::int32_t utcBias);
typedef std::uint64_t (DAL_CALL *PDirGetTimeFileRecordModify)(DirectoryIteratorHandle dirHandle, char *outBuffer, bool localTime, std::int32_t utcBias);
typedef bool (DAL_CALL *PForceDirectoryExport)(const char16_t *inDirPath);
typedef void (DAL_CALL *PPrintDebug)(bool newValue);
typedef bool	(DAL_CALL * PListErrors)();
typedef bool	(DAL_CALL * PGetLastErrorStringW)(wchar_t *outStr);
typedef bool	(DAL_CALL * PGetLastErrorString)(char *outStr);
typedef StorageHandle	(DAL_CALL * PCreateStorageHandle)(const wchar_t *fileName);
typedef void	(DAL_CALL * PCloseStorageHandle)(StorageHandle storageHandle);
typedef StorageType	(DAL_CALL * PGetStorageType)(StorageHandle storageHandle);
typedef PhysicalDriveInfoStruct	(DAL_CALL * PGetPhysicalDriveInfo)(StorageHandle storageHandle);
typedef int	(DAL_CALL * PGetNumberOfPartitions)(StorageHandle storageHandle);
typedef bool	(DAL_CALL * PGetPartitionInfoByNumber)(StorageHandle storageHandle, unsigned int selectedNumber, PartitionInfoStruct *outPartitionInfo);
typedef std::uint32_t	(DAL_CALL * PGetStorageBlockSize)(StorageHandle storageHandle);
typedef bool	(DAL_CALL * PSetStorageBlockSize)(StorageHandle storageHandle, std::uint32_t blockSize);
typedef StorageIteratorHandle	(DAL_CALL * PGetStorageIterator)(StorageHandle storageHandle);
typedef void	(DAL_CALL * PStorageBlockFirst)(StorageIteratorHandle storageIteratorHandle);
typedef void	(DAL_CALL * PStorageBlockNext)(StorageIteratorHandle storageIteratorHandle);
typedef bool	(DAL_CALL * PStorageBlockIsDone)(StorageIteratorHandle storageIteratorHandle);
typedef void	(DAL_CALL * PCloseStorageIterator)(StorageIteratorHandle storageIteratorHandle);
typedef std::int64_t (DAL_CALL * PGetStoragePosition)(StorageHandle storageHandle);
typedef bool	(DAL_CALL * PSetStoragePosition)(StorageHandle storageHandle, std::int64_t newPosition, OriginEnum newOrigin);
typedef std::int64_t	(DAL_CALL * PReadStorageData)(StorageHandle storageHandle, std::int64_t bytesToRead, std::uint8_t *dataBuffer);
typedef FileSystemTypeEnum	(DAL_CALL * PRecognizeFileSystem)(StorageHandle storageHandle, std::uint64_t startOffset);
typedef FileSystemHandle	(DAL_CALL * PCreateFileSystemHandle)(FileSystemTypeEnum fsType, StorageHandle storageHandle, std::uint64_t startOffset, std::uint64_t diskSize, std::uint16_t sectorSize);
typedef FileSystemHandle	(DAL_CALL * PFastCreateFileSystemHandle)(const wchar_t *fileName, std::uint64_t startOffset);
typedef void	(DAL_CALL * PCloseFileSystemHandle)(FileSystemHandle fileSystemHandle);
typedef FileSystemTypeEnum	(DAL_CALL * PGetFileSystemType)(FileSystemHandle fileSystemHandle);
typedef int	(DAL_CALL * PGetFileSystemTypeStringW)(FileSystemHandle fileSystemHandle, wchar_t *outType);
typedef int	(DAL_CALL * PGetFileSystemTypeString)(FileSystemHandle fileSystemHandle, char *outType);
typedef std::uint64_t	(DAL_CALL * PGetNumberOfClusters)(FileSystemHandle fileSystemHandle);
typedef std::uint64_t	(DAL_CALL * PGetFileSystemSize)(FileSystemHandle fileSystemHandle);
typedef std::uint64_t (DAL_CALL * PGetUsedSpaceSize)(FileSystemHandle fileSystemHandle);
typedef std::uint32_t	(DAL_CALL * PGetFileSystemClusterSize)(FileSystemHandle fileSystemHandle);
typedef int (DAL_CALL * PGetVolumeLabel)(FileSystemHandle fileSystemHandle, char *outLabel);
typedef int (DAL_CALL * PGetVolumeLabelW)(FileSystemHandle fileSystemHandle, wchar_t *outLabel);
typedef int (DAL_CALL * PGetVolumeSerial)(FileSystemHandle fileSystemHandle, char *outSerial);
typedef int (DAL_CALL * PGetVolumeSerialW)(FileSystemHandle fileSystemHandle, wchar_t *outSerial);
typedef VolumeInfoStruct (DAL_CALL * PGetVolumeInfo)(FileSystemHandle fileSystemHandle);
typedef ClusterIteratorHandle	(DAL_CALL * PGetClusterIterator)(FileSystemHandle fileSystemHandle);
typedef void	(DAL_CALL * PClusterFirst)(ClusterIteratorHandle clusterIteratorHandle);
typedef void	(DAL_CALL * PClusterNext)(ClusterIteratorHandle clusterIteratorHandle);
typedef bool	(DAL_CALL * PClusterIsDone)(ClusterIteratorHandle clusterIteratorHandle);
typedef bool	(DAL_CALL * PClusterIsUsed)(ClusterIteratorHandle clusterIteratorHandle);
typedef std::int64_t	(DAL_CALL * PGetCurrentCluster)(ClusterIteratorHandle clusterIteratorHandle, std::uint8_t *dataBuffer);
typedef void	(DAL_CALL * PCloseClusterIterator)(ClusterIteratorHandle clusterIteratorHandle);
typedef bool	(DAL_CALL * PSetFileSystemPosition)(FileSystemHandle fileSystemHandle, std::int64_t newPosition, OriginEnum newOrigin);
typedef std::int64_t	(DAL_CALL * PReadFileSystemData)(FileSystemHandle fileSystemHandle, std::uint64_t bytesToRead, std::uint8_t *dataBuffer);
typedef std::int64_t	(DAL_CALL * PReadClustersByNumber)(FileSystemHandle fileSystemHandle, std::uint64_t clusterId, std::uint32_t numberOfClusters, std::uint8_t *dataBuffer, const std::uint32_t bufferSize);
typedef FileHandle	(DAL_CALL * PCreateFileHandle)(FileSystemHandle fileSystemHandle, const wchar_t *fullPath);
typedef FileHandle	(DAL_CALL * PCreateFileHandleByRecordId)(FileSystemHandle fileSystemHandle, std::uint64_t recordId);
typedef std::int64_t	(DAL_CALL * PGetFileRecordId)(FileHandle fileHandle);
typedef int	(DAL_CALL * PFileGetNameW)(FileHandle fileHandle, wchar_t *outFileName);
typedef int	(DAL_CALL * PFileGetPathW)(FileHandle fileHandle, wchar_t *outFilePath);
typedef int	(DAL_CALL * PFileGetFullPathW)(FileHandle fileHandle, wchar_t *outFullPath);
typedef bool	(DAL_CALL * PFileIsDir)(FileHandle fileHandle);
typedef bool	(DAL_CALL * PFileIsLink)(FileHandle fileHandle);
typedef int (DAL_CALL * PGetLinkTargetW)(FileHandle fileHandle, wchar_t *outFullPath);
typedef int	(DAL_CALL * PGetNumberOfStreams)(FileHandle fileHandle);
typedef int	(DAL_CALL * PGetNumberOfFiles)(FileHandle fileHandle);
typedef std::int64_t	(DAL_CALL * PGetFileDataSize)(FileHandle fileHandle, int streamIndex);
typedef std::uint64_t	(DAL_CALL * PGetTimeFileCreate)(FileHandle fileHandle, char *outBuffer, bool localTime, std::int32_t utcBias);
typedef std::uint64_t	(DAL_CALL * PGetTimeFileModify)(FileHandle fileHandle, char *outBuffer, bool localTime, std::int32_t utcBias);
typedef std::uint64_t	(DAL_CALL * PGetTimeFileAccess)(FileHandle fileHandle, char *outBuffer, bool localTime, std::int32_t utcBias);
typedef std::uint64_t	(DAL_CALL * PGetTimeFileRecordModify)(FileHandle fileHandle, char *outBuffer, bool localTime, std::int32_t utcBias);
typedef bool	(DAL_CALL * PGetFileStdAttributes)(FileHandle fileHandle, char *outBuffer);
typedef bool(DAL_CALL * PGetFileHash)(FileHandle fileHandle, int streamIndex, unsigned int *outBuffer);
typedef int	(DAL_CALL * PRecognizeFileCustomSignature)(FileHandle fileHandle, int streamIndex, wchar_t *outName);
typedef bool	(DAL_CALL * PSaveFile)(FileHandle fileHandle, int streamIndex, const wchar_t *outFilePath);
typedef bool	(DAL_CALL * PSaveFileWithPath)(FileHandle fileHandle, const wchar_t *outPath);
typedef bool	(DAL_CALL * PSetFilePosition)(FileHandle fileHandle, int newStreamIndex, std::int64_t newPosition, OriginEnum newOrigin);
typedef std::int64_t	(DAL_CALL * PReadFileData)(FileHandle fileHandle, std::int64_t bytesToRead, std::uint8_t *dataBuffer);
typedef void	(DAL_CALL * PCloseFileHandle)(FileHandle fileHandle);
typedef DirectoryIteratorHandle	(DAL_CALL * PCreateDirectoryIteratorHandle)(FileHandle fileHandle);
typedef DirectoryIteratorHandle	(DAL_CALL * PCreateFileSystemLinearIteratorHandle)(FileSystemHandle fileSystemHandle, DirectoryIteratorMode mode);
typedef DirectoryIteratorHandle	(DAL_CALL * PCreateFileSystemMaskIteratorHandle)(FileSystemHandle fileSystemHandle, const wchar_t *fileMask, DirectoryIteratorMode mode);
typedef void	(DAL_CALL * PDirFirst)(DirectoryIteratorHandle dirHandle);
typedef void	(DAL_CALL * PDirNext)(DirectoryIteratorHandle dirHandle);
typedef bool	(DAL_CALL * PDirIsDone)(DirectoryIteratorHandle dirHandle);
typedef bool	(DAL_CALL * PDirFileIsDir)(DirectoryIteratorHandle dirHandle);
typedef bool	(DAL_CALL * PDirFileIsLink)(DirectoryIteratorHandle dirHandle);
typedef int	(DAL_CALL * PGetFileNameW)(DirectoryIteratorHandle dirHandle, wchar_t *outFileName);
typedef int	(DAL_CALL * PGetFilePathW)(DirectoryIteratorHandle dirHandle, wchar_t *outFilePath);
typedef int	(DAL_CALL * PGetFullPathW)(DirectoryIteratorHandle dirHandle, wchar_t *outFullPath);
typedef FileHandle	(DAL_CALL * PGetCurrentFile)(DirectoryIteratorHandle dirHandle);
typedef void	(DAL_CALL * PCloseDirectoryIterator)(DirectoryIteratorHandle dirHandle);
typedef int	(DAL_CALL * PRecognizeBufferCustomSignature)(const std::uint8_t *dataBuffer, unsigned int bufferSize, wchar_t *outName);
typedef bool	(DAL_CALL * PWriteDataToFileW)(const std::uint8_t *dataBuffer, std::uint64_t dataSize, const wchar_t *fileName, bool appendFile);
std::wstring ToWide(std::string_view text);
std::string FromWide(std::wstring_view text);
class Library {
 void* module_ = nullptr;
 void* symbol(const char* name) const;
public:
 Library() = default;
 ~Library();
 Library(const Library&) = delete;
 Library& operator=(const Library&) = delete;
 bool load(const std::filesystem::path& path, std::string& error);
 void close() noexcept;
 PHasError HasError = nullptr;
 PCreateFileHandleEx CreateFileHandleEx = nullptr;
 PFileIsAllocated FileIsAllocated = nullptr;
 PGetFileDataStreamNameW GetFileDataStreamNameW = nullptr;
 PGetFilePositionAbsoluteOffset GetFilePositionAbsoluteOffset = nullptr;
 PGetFileRecord GetFileRecord = nullptr;
 PGetDecodedDataSize GetDecodedDataSize = nullptr;
 PReadDecodedData ReadDecodedData = nullptr;
 PDirFileIsAllocated DirFileIsAllocated = nullptr;
 PDirGetFileDataSize DirGetFileDataSize = nullptr;
 PDirGetFileRecordId DirGetFileRecordId = nullptr;
 PDirGetTimeFileCreate DirGetTimeFileCreate = nullptr;
 PDirGetTimeFileModify DirGetTimeFileModify = nullptr;
 PDirGetTimeFileAccess DirGetTimeFileAccess = nullptr;
 PDirGetTimeFileRecordModify DirGetTimeFileRecordModify = nullptr;
 PForceDirectoryExport ForceDirectoryExport = nullptr;
PPrintDebug PrintDebug = nullptr;
 PListErrors ListErrors = nullptr;
 PGetLastErrorStringW GetLastErrorStringW = nullptr;
 PGetLastErrorString GetLastErrorString = nullptr;
 PCreateStorageHandle CreateStorageHandle = nullptr;
 PCloseStorageHandle CloseStorageHandle = nullptr;
 PGetStorageType GetStorageType = nullptr;
 PGetPhysicalDriveInfo GetPhysicalDriveInfo = nullptr;
 PGetNumberOfPartitions GetNumberOfPartitions = nullptr;
 PGetPartitionInfoByNumber GetPartitionInfoByNumber = nullptr;
 PGetStorageBlockSize GetStorageBlockSize = nullptr;
 PSetStorageBlockSize SetStorageBlockSize = nullptr;
 PGetStorageIterator GetStorageIterator = nullptr;
 PStorageBlockFirst StorageBlockFirst = nullptr;
 PStorageBlockNext StorageBlockNext = nullptr;
 PStorageBlockIsDone StorageBlockIsDone = nullptr;
 PCloseStorageIterator CloseStorageIterator = nullptr;
 PGetStoragePosition GetStoragePosition = nullptr;
 PSetStoragePosition SetStoragePosition = nullptr;
 PReadStorageData ReadStorageData = nullptr;
 PRecognizeFileSystem RecognizeFileSystem = nullptr;
 PCreateFileSystemHandle CreateFileSystemHandle = nullptr;
 PFastCreateFileSystemHandle FastCreateFileSystemHandle = nullptr;
 PCloseFileSystemHandle CloseFileSystemHandle = nullptr;
 PGetFileSystemType GetFileSystemType = nullptr;
 PGetFileSystemTypeStringW GetFileSystemTypeStringW = nullptr;
 PGetFileSystemTypeString GetFileSystemTypeString = nullptr;
 PGetNumberOfClusters GetNumberOfClusters = nullptr;
 PGetFileSystemSize GetFileSystemSize = nullptr;
 PGetUsedSpaceSize GetUsedSpaceSize = nullptr;
 PGetFileSystemClusterSize GetFileSystemClusterSize = nullptr;
 PGetVolumeLabel GetVolumeLabel = nullptr;
 PGetVolumeLabelW GetVolumeLabelW = nullptr;
 PGetVolumeSerial GetVolumeSerial = nullptr;
 PGetVolumeSerialW GetVolumeSerialW = nullptr;
 PGetVolumeInfo GetVolumeInfo = nullptr;
 PGetClusterIterator GetClusterIterator = nullptr;
 PClusterFirst ClusterFirst = nullptr;
 PClusterNext ClusterNext = nullptr;
 PClusterIsDone ClusterIsDone = nullptr;
 PClusterIsUsed ClusterIsUsed = nullptr;
 PGetCurrentCluster GetCurrentCluster = nullptr;
 PCloseClusterIterator CloseClusterIterator = nullptr;
 PSetFileSystemPosition SetFileSystemPosition = nullptr;
 PReadFileSystemData ReadFileSystemData = nullptr;
 PReadClustersByNumber ReadClustersByNumber = nullptr;
 PCreateFileHandle CreateFileHandle = nullptr;
 PCreateFileHandleByRecordId CreateFileHandleByRecordId = nullptr;
 PGetFileRecordId GetFileRecordId = nullptr;
 PFileGetNameW FileGetNameW = nullptr;
 PFileGetPathW FileGetPathW = nullptr;
 PFileGetFullPathW FileGetFullPathW = nullptr;
 PFileIsDir FileIsDir = nullptr;
 PFileIsLink FileIsLink = nullptr;
 PGetLinkTargetW GetLinkTargetW = nullptr;
 PGetNumberOfStreams GetNumberOfStreams = nullptr;
 PGetNumberOfFiles GetNumberOfFiles = nullptr;
 PGetFileDataSize GetFileDataSize = nullptr;
 PGetTimeFileCreate GetTimeFileCreate = nullptr;
 PGetTimeFileModify GetTimeFileModify = nullptr;
 PGetTimeFileAccess GetTimeFileAccess = nullptr;
 PGetTimeFileRecordModify GetTimeFileRecordModify = nullptr;
 PGetFileStdAttributes GetFileStdAttributes = nullptr;
 PGetFileHash GetFileHash = nullptr;
 PRecognizeFileCustomSignature RecognizeFileCustomSignature = nullptr;
 PSaveFile SaveFile = nullptr;
 PSaveFileWithPath SaveFileWithPath = nullptr;
 PSetFilePosition SetFilePosition = nullptr;
 PReadFileData ReadFileData = nullptr;
 PCloseFileHandle CloseFileHandle = nullptr;
 PCreateDirectoryIteratorHandle CreateDirectoryIteratorHandle = nullptr;
 PCreateFileSystemLinearIteratorHandle CreateFileSystemLinearIteratorHandle = nullptr;
 PCreateFileSystemMaskIteratorHandle CreateFileSystemMaskIteratorHandle = nullptr;
 PDirFirst DirFirst = nullptr;
 PDirNext DirNext = nullptr;
 PDirIsDone DirIsDone = nullptr;
 PDirFileIsDir DirFileIsDir = nullptr;
 PDirFileIsLink DirFileIsLink = nullptr;
 PGetFileNameW GetFileNameW = nullptr;
 PGetFilePathW GetFilePathW = nullptr;
 PGetFullPathW GetFullPathW = nullptr;
 PGetCurrentFile GetCurrentFile = nullptr;
 PCloseDirectoryIterator CloseDirectoryIterator = nullptr;
 PRecognizeBufferCustomSignature RecognizeBufferCustomSignature = nullptr;
 PWriteDataToFileW WriteDataToFileW = nullptr;
 };
static_assert(sizeof(PhysicalDriveInfoStruct)==136);
static_assert(offsetof(PhysicalDriveInfoStruct, Size)==128);
static_assert(sizeof(PartitionInfoStruct)==152);
static_assert(offsetof(PartitionInfoStruct, Name)==80);
}
