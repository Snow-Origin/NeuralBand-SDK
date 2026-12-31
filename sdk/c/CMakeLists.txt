cmake_minimum_required(VERSION 3.16)
project(wrist_sdk_consumer VERSION 0.5.0 LANGUAGES C)

if(WIN32)
  set(_WRIST_PLAT "win-x64")
  set(_WRIST_LIB "${CMAKE_CURRENT_SOURCE_DIR}/lib/${_WRIST_PLAT}/wrist_sdk.dll")
  set(_WRIST_IMPLIB "${CMAKE_CURRENT_SOURCE_DIR}/lib/${_WRIST_PLAT}/wrist_sdk.lib")
elseif(APPLE)
  if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm64|aarch64")
    set(_WRIST_PLAT "macos-arm64")
  else()
    set(_WRIST_PLAT "macos-x86_64")
  endif()
  set(_WRIST_LIB "${CMAKE_CURRENT_SOURCE_DIR}/lib/${_WRIST_PLAT}/libwrist_sdk.dylib")
else()
  set(_WRIST_PLAT "linux-x64")
  set(_WRIST_LIB "${CMAKE_CURRENT_SOURCE_DIR}/lib/${_WRIST_PLAT}/libwrist_sdk.so")
endif()

if(NOT EXISTS "${_WRIST_LIB}")
  message(FATAL_ERROR "Prebuilt wrist_sdk library not found for ${_WRIST_PLAT}: ${_WRIST_LIB}")
endif()

add_library(wrist_sdk SHARED IMPORTED GLOBAL)
add_library(EmbodiedBand::wrist_sdk ALIAS wrist_sdk)
set_target_properties(wrist_sdk PROPERTIES
  IMPORTED_LOCATION "${_WRIST_LIB}"
  INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
if(WIN32)
  if(NOT EXISTS "${_WRIST_IMPLIB}")
    message(FATAL_ERROR "Prebuilt import library not found: ${_WRIST_IMPLIB}")
  endif()
  set_target_properties(wrist_sdk PROPERTIES IMPORTED_IMPLIB "${_WRIST_IMPLIB}")
endif()

option(WRIST_BUILD_EXAMPLES "Build C examples linked against prebuilt wrist_sdk" ON)
if(WRIST_BUILD_EXAMPLES)
  add_executable(wrist_replay examples/replay.c)
  target_link_libraries(wrist_replay PRIVATE EmbodiedBand::wrist_sdk)
  set_target_properties(wrist_replay PROPERTIES
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
    BUILD_RPATH "${CMAKE_CURRENT_SOURCE_DIR}/lib/${_WRIST_PLAT}"
  )
  if(WIN32)
    add_custom_command(TARGET wrist_replay POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_WRIST_LIB}" "$<TARGET_FILE_DIR:wrist_replay>"
    )
  endif()

  if(UNIX AND NOT APPLE)
    add_executable(wrist_linux_capture examples/linux_capture.c)
    target_link_libraries(wrist_linux_capture PRIVATE EmbodiedBand::wrist_sdk)
    set_target_properties(wrist_linux_capture PROPERTIES
      C_STANDARD 99
      C_STANDARD_REQUIRED ON
      BUILD_RPATH "${CMAKE_CURRENT_SOURCE_DIR}/lib/${_WRIST_PLAT}"
    )
  endif()
endif()
