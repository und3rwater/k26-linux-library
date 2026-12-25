#include <gtest/gtest.h>
#include "../common/Api.h"
#include "../common/Handles.h"
#include <cstdlib>
#include <type_traits>
#include <iostream>

TEST(ApiTests, AdditionalExports)
{
    dal::Library lib;
    std::string error;
    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error)) << error;
    EXPECT_NE(lib.CreateFileHandleEx, nullptr);
    EXPECT_NE(lib.FileIsAllocated, nullptr);
    EXPECT_NE(lib.GetFileDataStreamNameW, nullptr);
    EXPECT_NE(lib.GetFilePositionAbsoluteOffset, nullptr);
    EXPECT_NE(lib.GetFileRecord, nullptr);
    EXPECT_NE(lib.GetDecodedDataSize, nullptr);
    EXPECT_NE(lib.ReadDecodedData, nullptr);
    EXPECT_NE(lib.DirFileIsAllocated, nullptr);
    EXPECT_NE(lib.DirGetFileDataSize, nullptr);
    EXPECT_NE(lib.DirGetFileRecordId, nullptr);
    EXPECT_NE(lib.DirGetTimeFileCreate, nullptr);
    EXPECT_NE(lib.DirGetTimeFileModify, nullptr);
    EXPECT_NE(lib.DirGetTimeFileAccess, nullptr);
    EXPECT_NE(lib.DirGetTimeFileRecordModify, nullptr);
    EXPECT_NE(lib.ForceDirectoryExport, nullptr);
    lib.close();
    EXPECT_EQ(lib.CreateFileHandleEx, nullptr);
    EXPECT_EQ(lib.FileIsAllocated, nullptr);
    EXPECT_EQ(lib.GetFileDataStreamNameW, nullptr);
    EXPECT_EQ(lib.GetFilePositionAbsoluteOffset, nullptr);
    EXPECT_EQ(lib.GetFileRecord, nullptr);
    EXPECT_EQ(lib.GetDecodedDataSize, nullptr);
    EXPECT_EQ(lib.ReadDecodedData, nullptr);
    EXPECT_EQ(lib.DirFileIsAllocated, nullptr);
    EXPECT_EQ(lib.DirGetFileDataSize, nullptr);
    EXPECT_EQ(lib.DirGetFileRecordId, nullptr);
    EXPECT_EQ(lib.DirGetTimeFileCreate, nullptr);
    EXPECT_EQ(lib.DirGetTimeFileModify, nullptr);
    EXPECT_EQ(lib.DirGetTimeFileAccess, nullptr);
    EXPECT_EQ(lib.DirGetTimeFileRecordModify, nullptr);
    EXPECT_EQ(lib.ForceDirectoryExport, nullptr);
}

TEST(ApiTests, MissingLibrary)
{
    dal::Library lib;
    std::string error;

    EXPECT_FALSE(lib.load("nonexistent_test.dll", error));
    EXPECT_FALSE(error.empty());
    EXPECT_EQ(lib.HasError, nullptr);
}

TEST(ApiTests, AsciiRoundTrip)
{
    std::string text = "test123";
    EXPECT_EQ(dal::FromWide(dal::ToWide(text)), text);
}

TEST(ApiTests, UnicodeRoundTrip)
{
    std::string text = u8"\u041F\u0440\u0438\u0432\u0435\u0442";
    EXPECT_EQ(dal::FromWide(dal::ToWide(text)), text);
}

TEST(ErrorsTests, RealLibraryLoads)
{
    dal::Library lib;
    std::string error;

    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error))
        << error;

    ASSERT_NE(lib.HasError, nullptr);
    ASSERT_NE(lib.GetLastErrorString, nullptr);
    ASSERT_NE(lib.GetLastErrorStringW, nullptr);
}

TEST(ErrorsTests, ReadErrorState)
{
    dal::Library lib;
    std::string error;

    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error))
        << error;

    ASSERT_NE(lib.HasError, nullptr);

    bool hasError = false;
    ASSERT_NO_THROW(hasError = lib.HasError());

    std::cout << "HasError: " << hasError << '\n';
}

TEST(ErrorsTests, ReadErrorMessage)
{
    dal::Library lib;
    std::string error;

    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error))
        << error;

    if (!lib.HasError())
        GTEST_SKIP() << "No active error";

    char message[65536] = {};

    ASSERT_TRUE(lib.GetLastErrorString(message));
    EXPECT_NE(message[0], '\0');
}

TEST(ErrorsTests, ReadWideErrorMessage)
{
    dal::Library lib;
    std::string error;

    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error))
        << error;

    if (!lib.HasError())
        GTEST_SKIP() << "No active error";

    wchar_t message[65536] = {};

    ASSERT_TRUE(lib.GetLastErrorStringW(message));
    EXPECT_NE(message[0], L'\0');
}

namespace {
int closeCount = 0;
int closedValue = -1;
void DAL_CALL fakeClose(int value) { ++closeCount; closedValue = value; }

template<class H> void checkHandle() {
    static_assert(!std::is_copy_constructible_v<H>);
    closeCount = 0;
    closedValue = -1;
    {
        H first(42, fakeClose);
        H second(std::move(first));
        EXPECT_FALSE(static_cast<bool>(first));
        EXPECT_TRUE(static_cast<bool>(second));
        EXPECT_EQ(second.get(), 42);
        H invalid(-1, fakeClose);
        EXPECT_FALSE(static_cast<bool>(invalid));
    }
    EXPECT_EQ(closeCount, 1);
    EXPECT_EQ(closedValue, 42);
}
}
TEST(ApiTests, HandleOwnership) {
    checkHandle<dal::Storage>();
    checkHandle<dal::FileSystem>();
    checkHandle<dal::File>();
    checkHandle<dal::DirIterator>();
}
TEST(ApiTests, StructureLayout) {
    EXPECT_EQ(sizeof(dal::FileSystemTypeEnum), 4u);
    EXPECT_EQ(sizeof(dal::OriginEnum), 4u);
    EXPECT_EQ(sizeof(dal::DirectoryIteratorMode), 4u);
    EXPECT_EQ(sizeof(dal::StorageType), 4u);
    EXPECT_EQ(sizeof(dal::OpenStorageMode), 4u);
    EXPECT_EQ(sizeof(dal::SmartStatus), 4u);
    EXPECT_EQ(sizeof(dal::PhysicalDriveInfoStruct), 136u);
    EXPECT_EQ(offsetof(dal::PhysicalDriveInfoStruct, Size), 128u);
    EXPECT_EQ(sizeof(dal::PartitionInfoStruct), 152u);
    EXPECT_EQ(offsetof(dal::PartitionInfoStruct, FirstSector), 16u);
    EXPECT_EQ(offsetof(dal::PartitionInfoStruct, Flags), 72u);
    EXPECT_EQ(offsetof(dal::PartitionInfoStruct, Name), 80u);
    EXPECT_EQ(sizeof(dal::VolumeInfoStruct), 96u);
    EXPECT_EQ(offsetof(dal::VolumeInfoStruct, TotalSize), 80u);
}
TEST(ApiTests, UnicodePathRoundTrip) {
    const std::string path = u8"images/\u043e\u0431\u0440\u0430\u0437_\U0001F600.img";
    EXPECT_EQ(dal::FromWide(dal::ToWide(path)), path);
}
TEST(ApiTests, CloseAndReload) {
    dal::Library lib;
    std::string error;
    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error)) << error;
    lib.close();
    EXPECT_EQ(lib.HasError, nullptr);
    EXPECT_EQ(lib.CreateStorageHandle, nullptr);
    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error)) << error;
    EXPECT_NE(lib.HasError, nullptr);
}
TEST(ErrorsTests, MissingImage)
{
    dal::Library lib;
    std::string error;
    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error)) << error;

    const auto path = std::filesystem::temp_directory_path()
        / "dal_missing_image_97bfc35e.img";

    ASSERT_FALSE(std::filesystem::exists(path));

    const auto wide = dal::ToWide(path.u8string());
    const bool before = lib.HasError();

    dal::Storage handle(
        lib.CreateStorageHandle(wide.c_str()),
        lib.CloseStorageHandle
    );

    EXPECT_EQ(handle.get(), dal::STORAGE_ERROR);
    ASSERT_TRUE(lib.HasError());

    char message[65536] = {};
    EXPECT_TRUE(lib.GetLastErrorString(message));
    EXPECT_NE(message[0], '\0');

    wchar_t wideMessage[65536] = {};
    EXPECT_TRUE(lib.GetLastErrorStringW(wideMessage));
    EXPECT_NE(wideMessage[0], L'\0');

    if (before)
        std::cout << "Error was already active before operation\n";
}

TEST(ErrorsTests, ListErrorsSmoke)
{
    dal::Library lib;
    std::string error;

    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error)) << error;
    ASSERT_NE(lib.ListErrors, nullptr);

    ASSERT_NO_THROW(lib.ListErrors());
}

TEST(ErrorsTests, ImageErrorTransition)
{
    const char* image = std::getenv("DAL_TEST_IMAGE");
    if (!image || !*image)
        GTEST_SKIP() << "Set DAL_TEST_IMAGE to a known-good image copy";

    const auto path = std::filesystem::u8path(image);
    ASSERT_TRUE(std::filesystem::is_regular_file(path)) << image;
    const auto missing = path.parent_path() / "dal_missing_97bfc35e.img";
    ASSERT_FALSE(std::filesystem::exists(missing));

    dal::Library lib;
    std::string error;
    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error)) << error;
    if (lib.HasError())
        GTEST_SKIP() << "DLL initialization error";

    const auto validPath = dal::ToWide(path.u8string());
    dal::Storage valid(lib.CreateStorageHandle(validPath.c_str()), lib.CloseStorageHandle);
    ASSERT_NE(valid.get(), dal::STORAGE_ERROR);
    ASSERT_FALSE(lib.HasError());

    const auto badPath = dal::ToWide(missing.u8string());
    dal::Storage invalid(lib.CreateStorageHandle(badPath.c_str()), lib.CloseStorageHandle);
    EXPECT_EQ(invalid.get(), dal::STORAGE_ERROR);
    EXPECT_TRUE(lib.HasError());
}

TEST(ErrorsTests, NoErrorState)
{
    dal::Library lib;
    std::string error;
    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error)) << error;

    if (lib.HasError())
        GTEST_SKIP() << "DLL initialization error";

    char message[65536] = {};
    wchar_t wideMessage[65536] = {};

    EXPECT_FALSE(lib.HasError());
    EXPECT_FALSE(lib.GetLastErrorString(message));
    EXPECT_FALSE(lib.GetLastErrorStringW(wideMessage));
}

TEST(ErrorsTests, PrintDebug)
{
    dal::Library lib;
    std::string error;
    ASSERT_TRUE(lib.load(DAL_LIBRARY_PATH, error)) << error;

    if (!lib.PrintDebug)
        GTEST_SKIP() << "PrintDebug export is absent";

    ASSERT_NO_THROW(lib.PrintDebug(true));
    ASSERT_NO_THROW(lib.PrintDebug(false));
}