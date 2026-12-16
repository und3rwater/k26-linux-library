#pragma once
#include "Api.h"
#include <utility>
namespace dal {
// Library must outlive all handles; do not close/reload it while handles exist.
template<class Tag> class UniqueHandle {
 int value_=-1;
 void (DAL_CALL *close_)(int)=nullptr;
public:
 UniqueHandle(int value, void (DAL_CALL *closer)(int)) noexcept:value_(value),close_(closer){}
 ~UniqueHandle(){if(value_!=-1 && close_)close_(value_);}
 UniqueHandle(const UniqueHandle&)=delete;
 UniqueHandle& operator=(const UniqueHandle&)=delete;
 UniqueHandle(UniqueHandle&& other) noexcept:value_(std::exchange(other.value_,-1)),close_(other.close_){}
 int get() const noexcept{return value_;}
 explicit operator bool() const noexcept{return value_!=-1;}
};
using Storage = UniqueHandle<struct StorageTag>;
using FileSystem = UniqueHandle<struct FileSystemTag>;
using File = UniqueHandle<struct FileTag>;
using DirIterator = UniqueHandle<struct DirTag>;
}
