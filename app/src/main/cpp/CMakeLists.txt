cmake_minimum_required(VERSION 3.22.1)
project("mpv_jni")

add_library(mpv_jni SHARED
    mpv_jni.cpp
)

target_include_directories(mpv_jni PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_library(mpv SHARED IMPORTED)
set_target_properties(mpv PROPERTIES
    IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/../jniLibs/${ANDROID_ABI}/libmpv.so
)

find_library(log-lib log)
find_library(android-lib android)

target_link_libraries(mpv_jni
    mpv
    ${log-lib}
    ${android-lib}
)
