cmake_minimum_required(VERSION 4.3)
project(desktop_pet_cxx)

set(CMAKE_CXX_STANDARD 23)
# 从Git仓库下载raylib
include(FetchContent) # 声明以下内容是需要从网络下载的
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # raylib库中包含了一些例子程序。这里设置不编译它们，可以让速度更快一些
FetchContent_Declare( # 这里说明具体下载的是谁，从那里下载，以及相关的参数
        raylib # 需要下载的库的名称
        # GIT_REPOSITORY https://github.com/raysan5/raylib.git # raylib官方Git仓库，需要较好的网络条件
        GIT_REPOSITORY http://47.95.246.101:3000/xinyun/raylib6_2.git # 本课程的raylib Git仓库镜像，速度更快
        GIT_TAG 6.2 # 使用的raylib版本号
        GIT_SHALLOW TRUE # 只下载相应的版本，不包含所有Git历史信息。下载速度更快
)
FetchContent_MakeAvailable(raylib) # 声明下载的raylib库可用，以便后续的指令链接它到工程

FetchContent_Declare(
        uiohook
#        GIT_REPOSITORY https://github.com/kwhat/libuiohook.git
        GIT_REPOSITORY http://47.95.246.101:3000/xinyun/libuiohook.git
        GIT_TAG 1.2.2
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(uiohook)


add_executable(desktop_pet_cxx main.cxx
        listener.cxx
        listener.hxx
        eye.cxx
        eye.hxx
        pet.cxx
        pet.hxx
        limb.cxx
        limb.hxx
        mouse.cxx
        mouse.hxx
        keyboard.cxx
        keyboard.hxx
        fur.cxx
        fur.hxx
)

target_include_directories(desktop_pet_cxx PRIVATE
        ${uiohook_SOURCE_DIR}/include
)
target_link_libraries(desktop_pet_cxx PRIVATE raylib uiohook)
