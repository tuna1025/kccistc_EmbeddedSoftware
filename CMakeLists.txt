# 이 프로젝트를 구성하는 데 필요한 최소 CMake 버전
cmake_minimum_required(VERSION 3.16)

# 프로젝트 이름은 msvc_cli이며 C 언어만 사용
project(msvc_cli C)

# C11 표준을 사용하고, 컴파일러가 반드시 이를 지원하도록 요구
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# MSVC의 일부 CRT 함수 관련 경고를 비활성화
add_definitions(-D_CRT_SECURE_NO_WARNINGS)

# 헤더 파일을 검색할 디렉터리 목록
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/app
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hw
    ${CMAKE_CURRENT_SOURCE_DIR}/src/cli
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hw/driver
)

# src 아래의 모든 C 소스 파일을 재귀적으로 수집
file(GLOB_RECURSE SOURCES
    "src/*.c"
)

# 수집한 소스 파일로 실행 파일 생성
add_executable(msvc_cli ${SOURCES})

# Windows API 사용에 필요한 라이브러리 연결
# 나중에 라이브러리를 추가할 경우 이 목록에 작성
target_link_libraries(msvc_cli PRIVATE Kernel32 Winmm)

# 소스 및 실행 시 사용하는 문자 인코딩을 UTF-8로 지정
target_compile_options(msvc_cli PRIVATE 
    "/utf-8"
)
