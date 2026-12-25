#include "Api.h"
#include <codecvt>
#include <locale>
#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif
namespace dal {
std::wstring ToWide(std::string_view text) {
 if constexpr(sizeof(wchar_t)==2) return std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>>{}.from_bytes(text.data(),text.data()+text.size());
 else return std::wstring_convert<std::codecvt_utf8<wchar_t>>{}.from_bytes(text.data(),text.data()+text.size());
}
std::string FromWide(std::wstring_view text) {
 if constexpr(sizeof(wchar_t)==2) return std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>>{}.to_bytes(text.data(),text.data()+text.size());
 else return std::wstring_convert<std::codecvt_utf8<wchar_t>>{}.to_bytes(text.data(),text.data()+text.size());
}
Library::~Library(){close();}
void* Library::symbol(const char* name) const {
#ifdef _WIN32
 return reinterpret_cast<void*>(GetProcAddress(static_cast<HMODULE>(module_),name));
#else
 return dlsym(module_,name);
#endif
}
void Library::close() noexcept {
 HasError=nullptr;
 CreateFileHandleEx=nullptr;
 FileIsAllocated=nullptr;
 GetFileDataStreamNameW=nullptr;
 GetFilePositionAbsoluteOffset=nullptr;
 GetFileRecord=nullptr;
 GetDecodedDataSize=nullptr;
 ReadDecodedData=nullptr;
 DirFileIsAllocated=nullptr;
 DirGetFileDataSize=nullptr;
 DirGetFileRecordId=nullptr;
 DirGetTimeFileCreate=nullptr;
 DirGetTimeFileModify=nullptr;
 DirGetTimeFileAccess=nullptr;
 DirGetTimeFileRecordModify=nullptr;
 ForceDirectoryExport=nullptr;
 PrintDebug=nullptr;
 ListErrors=nullptr;
 GetLastErrorStringW=nullptr;
 GetLastErrorString=nullptr;
 CreateStorageHandle=nullptr;
 CloseStorageHandle=nullptr;
 GetStorageType=nullptr;
 GetPhysicalDriveInfo=nullptr;
 GetNumberOfPartitions=nullptr;
 GetPartitionInfoByNumber=nullptr;
 GetStorageBlockSize=nullptr;
 SetStorageBlockSize=nullptr;
 GetStorageIterator=nullptr;
 StorageBlockFirst=nullptr;
 StorageBlockNext=nullptr;
 StorageBlockIsDone=nullptr;
 CloseStorageIterator=nullptr;
 GetStoragePosition=nullptr;
 SetStoragePosition=nullptr;
 ReadStorageData=nullptr;
 RecognizeFileSystem=nullptr;
 CreateFileSystemHandle=nullptr;
 FastCreateFileSystemHandle=nullptr;
 CloseFileSystemHandle=nullptr;
 GetFileSystemType=nullptr;
 GetFileSystemTypeStringW=nullptr;
 GetFileSystemTypeString=nullptr;
 GetNumberOfClusters=nullptr;
 GetFileSystemSize=nullptr;
 GetUsedSpaceSize=nullptr;
 GetFileSystemClusterSize=nullptr;
 GetVolumeLabel=nullptr;
 GetVolumeLabelW=nullptr;
 GetVolumeSerial=nullptr;
 GetVolumeSerialW=nullptr;
 GetVolumeInfo=nullptr;
 GetClusterIterator=nullptr;
 ClusterFirst=nullptr;
 ClusterNext=nullptr;
 ClusterIsDone=nullptr;
 ClusterIsUsed=nullptr;
 GetCurrentCluster=nullptr;
 CloseClusterIterator=nullptr;
 SetFileSystemPosition=nullptr;
 ReadFileSystemData=nullptr;
 ReadClustersByNumber=nullptr;
 CreateFileHandle=nullptr;
 CreateFileHandleByRecordId=nullptr;
 GetFileRecordId=nullptr;
 FileGetNameW=nullptr;
 FileGetPathW=nullptr;
 FileGetFullPathW=nullptr;
 FileIsDir=nullptr;
 FileIsLink=nullptr;
 GetLinkTargetW=nullptr;
 GetNumberOfStreams=nullptr;
 GetNumberOfFiles=nullptr;
 GetFileDataSize=nullptr;
 GetTimeFileCreate=nullptr;
 GetTimeFileModify=nullptr;
 GetTimeFileAccess=nullptr;
 GetTimeFileRecordModify=nullptr;
 GetFileStdAttributes=nullptr;
 GetFileHash=nullptr;
 RecognizeFileCustomSignature=nullptr;
 SaveFile=nullptr;
 SaveFileWithPath=nullptr;
 SetFilePosition=nullptr;
 ReadFileData=nullptr;
 CloseFileHandle=nullptr;
 CreateDirectoryIteratorHandle=nullptr;
 CreateFileSystemLinearIteratorHandle=nullptr;
 CreateFileSystemMaskIteratorHandle=nullptr;
 DirFirst=nullptr;
 DirNext=nullptr;
 DirIsDone=nullptr;
 DirFileIsDir=nullptr;
 DirFileIsLink=nullptr;
 GetFileNameW=nullptr;
 GetFilePathW=nullptr;
 GetFullPathW=nullptr;
 GetCurrentFile=nullptr;
 CloseDirectoryIterator=nullptr;
 RecognizeBufferCustomSignature=nullptr;
 WriteDataToFileW=nullptr;
 if(module_){
#ifdef _WIN32
 FreeLibrary(static_cast<HMODULE>(module_));
#else
 dlclose(module_);
#endif
 module_=nullptr;
 }
}
bool Library::load(const std::filesystem::path& path,std::string& error){
 close(); error.clear();
#ifdef _WIN32
 module_=LoadLibraryW(path.c_str());
 if(!module_){error="LoadLibraryW error: "+std::to_string(GetLastError());return false;}
#else
 module_=dlopen(path.c_str(),RTLD_NOW|RTLD_LOCAL);
 if(!module_){error=dlerror();return false;}
#endif
 HasError=reinterpret_cast<PHasError>(symbol("HasError"));
 if(!HasError){error="Missing symbol: HasError";close();return false;}
 // Optional for older libraries. Check before calling.
 CreateFileHandleEx=reinterpret_cast<PCreateFileHandleEx>(symbol("CreateFileHandleEx"));
 FileIsAllocated=reinterpret_cast<PFileIsAllocated>(symbol("FileIsAllocated"));
 GetFileDataStreamNameW=reinterpret_cast<PGetFileDataStreamNameW>(symbol("GetFileDataStreamNameW"));
 GetFilePositionAbsoluteOffset=reinterpret_cast<PGetFilePositionAbsoluteOffset>(symbol("GetFilePositionAbsoluteOffset"));
 GetFileRecord=reinterpret_cast<PGetFileRecord>(symbol("GetFileRecord"));
 GetDecodedDataSize=reinterpret_cast<PGetDecodedDataSize>(symbol("GetDecodedDataSize"));
 ReadDecodedData=reinterpret_cast<PReadDecodedData>(symbol("ReadDecodedData"));
 DirFileIsAllocated=reinterpret_cast<PDirFileIsAllocated>(symbol("DirFileIsAllocated"));
 DirGetFileDataSize=reinterpret_cast<PDirGetFileDataSize>(symbol("DirGetFileDataSize"));
 DirGetFileRecordId=reinterpret_cast<PDirGetFileRecordId>(symbol("DirGetFileRecordId"));
 DirGetTimeFileCreate=reinterpret_cast<PDirGetTimeFileCreate>(symbol("DirGetTimeFileCreate"));
 DirGetTimeFileModify=reinterpret_cast<PDirGetTimeFileModify>(symbol("DirGetTimeFileModify"));
 DirGetTimeFileAccess=reinterpret_cast<PDirGetTimeFileAccess>(symbol("DirGetTimeFileAccess"));
 DirGetTimeFileRecordModify=reinterpret_cast<PDirGetTimeFileRecordModify>(symbol("DirGetTimeFileRecordModify"));
 ForceDirectoryExport=reinterpret_cast<PForceDirectoryExport>(symbol("ForceDirectoryExport"));
 PrintDebug=reinterpret_cast<PPrintDebug>(symbol("PrintDebug"));
 ListErrors=reinterpret_cast<PListErrors>(symbol("ListErrors"));
 if(!ListErrors){error="Missing symbol: ListErrors";close();return false;}
 GetLastErrorStringW=reinterpret_cast<PGetLastErrorStringW>(symbol("GetLastErrorStringW"));
 if(!GetLastErrorStringW){error="Missing symbol: GetLastErrorStringW";close();return false;}
 GetLastErrorString=reinterpret_cast<PGetLastErrorString>(symbol("GetLastErrorString"));
 if(!GetLastErrorString){error="Missing symbol: GetLastErrorString";close();return false;}
 CreateStorageHandle=reinterpret_cast<PCreateStorageHandle>(symbol("CreateStorageHandle"));
 if(!CreateStorageHandle){error="Missing symbol: CreateStorageHandle";close();return false;}
 CloseStorageHandle=reinterpret_cast<PCloseStorageHandle>(symbol("CloseStorageHandle"));
 if(!CloseStorageHandle){error="Missing symbol: CloseStorageHandle";close();return false;}
 GetStorageType=reinterpret_cast<PGetStorageType>(symbol("GetStorageType"));
 if(!GetStorageType){error="Missing symbol: GetStorageType";close();return false;}
 GetPhysicalDriveInfo=reinterpret_cast<PGetPhysicalDriveInfo>(symbol("GetPhysicalDriveInfo"));
 if(!GetPhysicalDriveInfo){error="Missing symbol: GetPhysicalDriveInfo";close();return false;}
 GetNumberOfPartitions=reinterpret_cast<PGetNumberOfPartitions>(symbol("GetNumberOfPartitions"));
 if(!GetNumberOfPartitions){error="Missing symbol: GetNumberOfPartitions";close();return false;}
 GetPartitionInfoByNumber=reinterpret_cast<PGetPartitionInfoByNumber>(symbol("GetPartitionInfoByNumber"));
 if(!GetPartitionInfoByNumber){error="Missing symbol: GetPartitionInfoByNumber";close();return false;}
 GetStorageBlockSize=reinterpret_cast<PGetStorageBlockSize>(symbol("GetStorageBlockSize"));
 if(!GetStorageBlockSize){error="Missing symbol: GetStorageBlockSize";close();return false;}
 SetStorageBlockSize=reinterpret_cast<PSetStorageBlockSize>(symbol("SetStorageBlockSize"));
 if(!SetStorageBlockSize){error="Missing symbol: SetStorageBlockSize";close();return false;}
 GetStorageIterator=reinterpret_cast<PGetStorageIterator>(symbol("GetStorageIterator"));
 if(!GetStorageIterator){error="Missing symbol: GetStorageIterator";close();return false;}
 StorageBlockFirst=reinterpret_cast<PStorageBlockFirst>(symbol("StorageBlockFirst"));
 if(!StorageBlockFirst){error="Missing symbol: StorageBlockFirst";close();return false;}
 StorageBlockNext=reinterpret_cast<PStorageBlockNext>(symbol("StorageBlockNext"));
 if(!StorageBlockNext){error="Missing symbol: StorageBlockNext";close();return false;}
 StorageBlockIsDone=reinterpret_cast<PStorageBlockIsDone>(symbol("StorageBlockIsDone"));
 if(!StorageBlockIsDone){error="Missing symbol: StorageBlockIsDone";close();return false;}
 CloseStorageIterator=reinterpret_cast<PCloseStorageIterator>(symbol("CloseStorageIterator"));
 if(!CloseStorageIterator){error="Missing symbol: CloseStorageIterator";close();return false;}
 GetStoragePosition=reinterpret_cast<PGetStoragePosition>(symbol("GetStoragePosition"));
 if(!GetStoragePosition){error="Missing symbol: GetStoragePosition";close();return false;}
 SetStoragePosition=reinterpret_cast<PSetStoragePosition>(symbol("SetStoragePosition"));
 if(!SetStoragePosition){error="Missing symbol: SetStoragePosition";close();return false;}
 ReadStorageData=reinterpret_cast<PReadStorageData>(symbol("ReadStorageData"));
 if(!ReadStorageData){error="Missing symbol: ReadStorageData";close();return false;}
 RecognizeFileSystem=reinterpret_cast<PRecognizeFileSystem>(symbol("RecognizeFileSystem"));
 if(!RecognizeFileSystem){error="Missing symbol: RecognizeFileSystem";close();return false;}
 CreateFileSystemHandle=reinterpret_cast<PCreateFileSystemHandle>(symbol("CreateFileSystemHandle"));
 if(!CreateFileSystemHandle){error="Missing symbol: CreateFileSystemHandle";close();return false;}
 FastCreateFileSystemHandle=reinterpret_cast<PFastCreateFileSystemHandle>(symbol("FastCreateFileSystemHandle"));
 if(!FastCreateFileSystemHandle){error="Missing symbol: FastCreateFileSystemHandle";close();return false;}
 CloseFileSystemHandle=reinterpret_cast<PCloseFileSystemHandle>(symbol("CloseFileSystemHandle"));
 if(!CloseFileSystemHandle){error="Missing symbol: CloseFileSystemHandle";close();return false;}
 GetFileSystemType=reinterpret_cast<PGetFileSystemType>(symbol("GetFileSystemType"));
 if(!GetFileSystemType){error="Missing symbol: GetFileSystemType";close();return false;}
 GetFileSystemTypeStringW=reinterpret_cast<PGetFileSystemTypeStringW>(symbol("GetFileSystemTypeStringW"));
 if(!GetFileSystemTypeStringW){error="Missing symbol: GetFileSystemTypeStringW";close();return false;}
 GetFileSystemTypeString=reinterpret_cast<PGetFileSystemTypeString>(symbol("GetFileSystemTypeString"));
 if(!GetFileSystemTypeString){error="Missing symbol: GetFileSystemTypeString";close();return false;}
 GetNumberOfClusters=reinterpret_cast<PGetNumberOfClusters>(symbol("GetNumberOfClusters"));
 if(!GetNumberOfClusters){error="Missing symbol: GetNumberOfClusters";close();return false;}
 GetFileSystemSize=reinterpret_cast<PGetFileSystemSize>(symbol("GetFileSystemSize"));
 if(!GetFileSystemSize){error="Missing symbol: GetFileSystemSize";close();return false;}
 GetUsedSpaceSize=reinterpret_cast<PGetUsedSpaceSize>(symbol("GetUsedSpaceSize"));
 if(!GetUsedSpaceSize){error="Missing symbol: GetUsedSpaceSize";close();return false;}
 GetFileSystemClusterSize=reinterpret_cast<PGetFileSystemClusterSize>(symbol("GetFileSystemClusterSize"));
 if(!GetFileSystemClusterSize){error="Missing symbol: GetFileSystemClusterSize";close();return false;}
 GetVolumeLabel=reinterpret_cast<PGetVolumeLabel>(symbol("GetVolumeLabel"));
 if(!GetVolumeLabel){error="Missing symbol: GetVolumeLabel";close();return false;}
 GetVolumeLabelW=reinterpret_cast<PGetVolumeLabelW>(symbol("GetVolumeLabelW"));
 if(!GetVolumeLabelW){error="Missing symbol: GetVolumeLabelW";close();return false;}
 GetVolumeSerial=reinterpret_cast<PGetVolumeSerial>(symbol("GetVolumeSerial"));
 if(!GetVolumeSerial){error="Missing symbol: GetVolumeSerial";close();return false;}
 GetVolumeSerialW=reinterpret_cast<PGetVolumeSerialW>(symbol("GetVolumeSerialW"));
 if(!GetVolumeSerialW){error="Missing symbol: GetVolumeSerialW";close();return false;}
 GetVolumeInfo=reinterpret_cast<PGetVolumeInfo>(symbol("GetVolumeInfo"));
 if(!GetVolumeInfo){error="Missing symbol: GetVolumeInfo";close();return false;}
 GetClusterIterator=reinterpret_cast<PGetClusterIterator>(symbol("GetClusterIterator"));
 if(!GetClusterIterator){error="Missing symbol: GetClusterIterator";close();return false;}
 ClusterFirst=reinterpret_cast<PClusterFirst>(symbol("ClusterFirst"));
 if(!ClusterFirst){error="Missing symbol: ClusterFirst";close();return false;}
 ClusterNext=reinterpret_cast<PClusterNext>(symbol("ClusterNext"));
 if(!ClusterNext){error="Missing symbol: ClusterNext";close();return false;}
 ClusterIsDone=reinterpret_cast<PClusterIsDone>(symbol("ClusterIsDone"));
 if(!ClusterIsDone){error="Missing symbol: ClusterIsDone";close();return false;}
 ClusterIsUsed=reinterpret_cast<PClusterIsUsed>(symbol("ClusterIsUsed"));
 if(!ClusterIsUsed){error="Missing symbol: ClusterIsUsed";close();return false;}
 GetCurrentCluster=reinterpret_cast<PGetCurrentCluster>(symbol("GetCurrentCluster"));
 if(!GetCurrentCluster){error="Missing symbol: GetCurrentCluster";close();return false;}
 CloseClusterIterator=reinterpret_cast<PCloseClusterIterator>(symbol("CloseClusterIterator"));
 if(!CloseClusterIterator){error="Missing symbol: CloseClusterIterator";close();return false;}
 SetFileSystemPosition=reinterpret_cast<PSetFileSystemPosition>(symbol("SetFileSystemPosition"));
 if(!SetFileSystemPosition){error="Missing symbol: SetFileSystemPosition";close();return false;}
 ReadFileSystemData=reinterpret_cast<PReadFileSystemData>(symbol("ReadFileSystemData"));
 if(!ReadFileSystemData){error="Missing symbol: ReadFileSystemData";close();return false;}
 ReadClustersByNumber=reinterpret_cast<PReadClustersByNumber>(symbol("ReadClustersByNumber"));
 if(!ReadClustersByNumber){error="Missing symbol: ReadClustersByNumber";close();return false;}
 CreateFileHandle=reinterpret_cast<PCreateFileHandle>(symbol("CreateFileHandle"));
 if(!CreateFileHandle){error="Missing symbol: CreateFileHandle";close();return false;}
 CreateFileHandleByRecordId=reinterpret_cast<PCreateFileHandleByRecordId>(symbol("CreateFileHandleByRecordId"));
 if(!CreateFileHandleByRecordId){error="Missing symbol: CreateFileHandleByRecordId";close();return false;}
 GetFileRecordId=reinterpret_cast<PGetFileRecordId>(symbol("GetFileRecordId"));
 if(!GetFileRecordId){error="Missing symbol: GetFileRecordId";close();return false;}
 FileGetNameW=reinterpret_cast<PFileGetNameW>(symbol("FileGetNameW"));
 if(!FileGetNameW){error="Missing symbol: FileGetNameW";close();return false;}
 FileGetPathW=reinterpret_cast<PFileGetPathW>(symbol("FileGetPathW"));
 if(!FileGetPathW){error="Missing symbol: FileGetPathW";close();return false;}
 FileGetFullPathW=reinterpret_cast<PFileGetFullPathW>(symbol("FileGetFullPathW"));
 if(!FileGetFullPathW){error="Missing symbol: FileGetFullPathW";close();return false;}
 FileIsDir=reinterpret_cast<PFileIsDir>(symbol("FileIsDir"));
 if(!FileIsDir){error="Missing symbol: FileIsDir";close();return false;}
 FileIsLink=reinterpret_cast<PFileIsLink>(symbol("FileIsLink"));
 if(!FileIsLink){error="Missing symbol: FileIsLink";close();return false;}
 GetLinkTargetW=reinterpret_cast<PGetLinkTargetW>(symbol("GetLinkTargetW"));
 if(!GetLinkTargetW){error="Missing symbol: GetLinkTargetW";close();return false;}
 GetNumberOfStreams=reinterpret_cast<PGetNumberOfStreams>(symbol("GetNumberOfStreams"));
 if(!GetNumberOfStreams){error="Missing symbol: GetNumberOfStreams";close();return false;}
 GetNumberOfFiles=reinterpret_cast<PGetNumberOfFiles>(symbol("GetNumberOfFiles"));
 if(!GetNumberOfFiles){error="Missing symbol: GetNumberOfFiles";close();return false;}
 GetFileDataSize=reinterpret_cast<PGetFileDataSize>(symbol("GetFileDataSize"));
 if(!GetFileDataSize){error="Missing symbol: GetFileDataSize";close();return false;}
 GetTimeFileCreate=reinterpret_cast<PGetTimeFileCreate>(symbol("GetTimeFileCreate"));
 if(!GetTimeFileCreate){error="Missing symbol: GetTimeFileCreate";close();return false;}
 GetTimeFileModify=reinterpret_cast<PGetTimeFileModify>(symbol("GetTimeFileModify"));
 if(!GetTimeFileModify){error="Missing symbol: GetTimeFileModify";close();return false;}
 GetTimeFileAccess=reinterpret_cast<PGetTimeFileAccess>(symbol("GetTimeFileAccess"));
 if(!GetTimeFileAccess){error="Missing symbol: GetTimeFileAccess";close();return false;}
 GetTimeFileRecordModify=reinterpret_cast<PGetTimeFileRecordModify>(symbol("GetTimeFileRecordModify"));
 if(!GetTimeFileRecordModify){error="Missing symbol: GetTimeFileRecordModify";close();return false;}
 GetFileStdAttributes=reinterpret_cast<PGetFileStdAttributes>(symbol("GetFileStdAttributes"));
 if(!GetFileStdAttributes){error="Missing symbol: GetFileStdAttributes";close();return false;}
 GetFileHash=reinterpret_cast<PGetFileHash>(symbol("GetFileHash"));
 if(!GetFileHash){error="Missing symbol: GetFileHash";close();return false;}
 RecognizeFileCustomSignature=reinterpret_cast<PRecognizeFileCustomSignature>(symbol("RecognizeFileCustomSignature"));
 // Optional: absent from supplied DLL; check pointer before calling.
 SaveFile=reinterpret_cast<PSaveFile>(symbol("SaveFile"));
 if(!SaveFile){error="Missing symbol: SaveFile";close();return false;}
 SaveFileWithPath=reinterpret_cast<PSaveFileWithPath>(symbol("SaveFileWithPath"));
 if(!SaveFileWithPath){error="Missing symbol: SaveFileWithPath";close();return false;}
 SetFilePosition=reinterpret_cast<PSetFilePosition>(symbol("SetFilePosition"));
 if(!SetFilePosition){error="Missing symbol: SetFilePosition";close();return false;}
 ReadFileData=reinterpret_cast<PReadFileData>(symbol("ReadFileData"));
 if(!ReadFileData){error="Missing symbol: ReadFileData";close();return false;}
 CloseFileHandle=reinterpret_cast<PCloseFileHandle>(symbol("CloseFileHandle"));
 if(!CloseFileHandle){error="Missing symbol: CloseFileHandle";close();return false;}
 CreateDirectoryIteratorHandle=reinterpret_cast<PCreateDirectoryIteratorHandle>(symbol("CreateDirectoryIteratorHandle"));
 if(!CreateDirectoryIteratorHandle){error="Missing symbol: CreateDirectoryIteratorHandle";close();return false;}
 CreateFileSystemLinearIteratorHandle=reinterpret_cast<PCreateFileSystemLinearIteratorHandle>(symbol("CreateFileSystemLinearIteratorHandle"));
 if(!CreateFileSystemLinearIteratorHandle){error="Missing symbol: CreateFileSystemLinearIteratorHandle";close();return false;}
 CreateFileSystemMaskIteratorHandle=reinterpret_cast<PCreateFileSystemMaskIteratorHandle>(symbol("CreateFileSystemMaskIteratorHandle"));
 if(!CreateFileSystemMaskIteratorHandle){error="Missing symbol: CreateFileSystemMaskIteratorHandle";close();return false;}
 DirFirst=reinterpret_cast<PDirFirst>(symbol("DirFirst"));
 if(!DirFirst){error="Missing symbol: DirFirst";close();return false;}
 DirNext=reinterpret_cast<PDirNext>(symbol("DirNext"));
 if(!DirNext){error="Missing symbol: DirNext";close();return false;}
 DirIsDone=reinterpret_cast<PDirIsDone>(symbol("DirIsDone"));
 if(!DirIsDone){error="Missing symbol: DirIsDone";close();return false;}
 DirFileIsDir=reinterpret_cast<PDirFileIsDir>(symbol("DirFileIsDir"));
 if(!DirFileIsDir){error="Missing symbol: DirFileIsDir";close();return false;}
 DirFileIsLink=reinterpret_cast<PDirFileIsLink>(symbol("DirFileIsLink"));
 if(!DirFileIsLink){error="Missing symbol: DirFileIsLink";close();return false;}
 GetFileNameW=reinterpret_cast<PGetFileNameW>(symbol("GetFileNameW"));
 if(!GetFileNameW){error="Missing symbol: GetFileNameW";close();return false;}
 GetFilePathW=reinterpret_cast<PGetFilePathW>(symbol("GetFilePathW"));
 if(!GetFilePathW){error="Missing symbol: GetFilePathW";close();return false;}
 GetFullPathW=reinterpret_cast<PGetFullPathW>(symbol("GetFullPathW"));
 if(!GetFullPathW){error="Missing symbol: GetFullPathW";close();return false;}
 GetCurrentFile=reinterpret_cast<PGetCurrentFile>(symbol("GetCurrentFile"));
 if(!GetCurrentFile){error="Missing symbol: GetCurrentFile";close();return false;}
 CloseDirectoryIterator=reinterpret_cast<PCloseDirectoryIterator>(symbol("CloseDirectoryIterator"));
 if(!CloseDirectoryIterator){error="Missing symbol: CloseDirectoryIterator";close();return false;}
 RecognizeBufferCustomSignature=reinterpret_cast<PRecognizeBufferCustomSignature>(symbol("RecognizeBufferCustomSignature"));
 // Optional: absent from supplied DLL; check pointer before calling.
 WriteDataToFileW=reinterpret_cast<PWriteDataToFileW>(symbol("WriteDataToFileW"));
 if(!WriteDataToFileW){error="Missing symbol: WriteDataToFileW";close();return false;}
 return true;
}
}
