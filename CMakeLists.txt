# CMakeList.txt : CMake project for SQLiteTest2, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()


include("C:/Program Files/Microsoft Visual Studio/2022/Community/VC/vcpkg/scripts/buildsystems/vcpkg.cmake")

project ("SQLiteTest2")

find_package(taglib CONFIG REQUIRED)
find_package(SqliteOrm CONFIG REQUIRED)

# Add source to this project's executable.
add_executable (SQLiteTest2 "SQLiteTest2.cpp") # "SQLiteTest2.h")

target_link_libraries(SQLiteTest2 PRIVATE sqlite_orm::sqlite_orm TagLib::TagLib)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET SQLiteTest2 PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
