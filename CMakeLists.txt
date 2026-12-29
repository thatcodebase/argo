cmake_minimum_required(VERSION 3.10)

project(argo LANGUAGES CXX C)
set(CMAKE_CXX_STANDARD 11)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    include(GNUInstallDirs)
    set(THREADS_PREFER_PTHREAD_FLAG ON)
    add_compile_options(
        -fvisibility=hidden
        -Wno-deprecated-declarations
        -Wno-deprecated-register
    )
    find_package(Threads REQUIRED)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
    add_definitions(
        -D_WIN32_WINNT=0x0601
        -DNOMINMAX
        -DVC_EXTRALEAN
        -DWIN32_LEAN_AND_MEAN
        -D_CRT_SECURE_NO_WARNINGS
        -D_SCL_SECURE_NO_WARNINGS
        -D_WINSOCK_DEPRECATED_NO_WARNINGS
    )
endif()

set (LIB_SRCS
    api.cpp
    base64.cpp
    driver.cpp
    random.cpp
)

set (PUB_HDRS
    iapi.h
    idriver.h
)

add_library(libargo SHARED ${LIB_SRCS})

set_target_properties(libargo PROPERTIES
    PREFIX ""
    POSITION_INDEPENDENT_CODE TRUE
    PUBLIC_HEADER "${PUB_HDRS}"
)

target_include_directories(libargo INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include/libargo>
)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_link_libraries(libargo PRIVATE Threads::Threads)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES MSVC)
    target_link_libraries(libargo wsock32 ws2_32)
    target_compile_definitions(libargo PUBLIC _WINDLL)
endif()
 
add_executable(testargo testargo.cpp)
target_link_libraries(testargo libargo)

add_executable(argo argo.cpp)
target_link_libraries(argo libargo)

if(WIN32)
    # Runtime binaries go to Program Files
    set(INSTALL_BIN_DIR "C:/Program Files/Argo/bin")
    set(INSTALL_LIB_DIR "C:/Program Files/Argo/lib")
    set(INSTALL_INCLUDE_DIR "C:/Program Files/Argo/include")
    # Config files go to ProgramData
    set(INSTALL_CONFIG_DIR "C:/ProgramData/Argo")
else()
    # Unix-like defaults
    set(INSTALL_BIN_DIR "/usr/local/argo/bin")
    set(INSTALL_LIB_DIR "/usr/local/argo/lib")
    set(INSTALL_INCLUDE_DIR "/usr/local/argo/include")
    set(INSTALL_CONFIG_DIR "/etc/argo")
endif()

install(TARGETS libargo EXPORT libargo
    PUBLIC_HEADER DESTINATION "${INSTALL_INCLUDE_DIR}/libargo"
    RUNTIME       DESTINATION "${INSTALL_BIN_DIR}"
    LIBRARY       DESTINATION "${INSTALL_LIB_DIR}"
    ARCHIVE       DESTINATION "${INSTALL_LIB_DIR}"
)

install(EXPORT libargo
    DESTINATION "${INSTALL_LIB_DIR}/cmake/libargo"
    FILE libargo.cmake
)

install(TARGETS testargo argo
    RUNTIME DESTINATION ${INSTALL_BIN_DIR}
)

install(FILES "${CMAKE_SOURCE_DIR}/argo.cfg"
              "${CMAKE_SOURCE_DIR}/argo.json"
    DESTINATION "${INSTALL_CONFIG_DIR}"
)
