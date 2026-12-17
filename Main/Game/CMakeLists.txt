cmake_minimum_required(VERSION 3.10)
project(MyGameServer VERSION 1.0)

# C++17 표준 사용 설정
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

file(GLOB_RECURSE BASE_SERVER_SRC CONFIGURE_DEPENDS "../../Core/Server/*.cpp")
file(GLOB_RECURSE UTILS_SRC CONFIGURE_DEPENDS "../../Core/Utils/*.cpp")
file(GLOB_RECURSE AOI_SRC CONFIGURE_DEPENDS "AOI/*.cpp")
file(GLOB MAIN CONFIGURE_DEPENDS "*.cpp")

message(STATUS "BASE_SERVER_SRC = ${BASE_SERVER_SRC}")
message(STATUS "UTILS_SRC = ${UTILS_SRC}")
message(STATUS "AOI_SRC = ${AOI_SRC}")
message(STATUS "MAIN = ${MAIN}")

add_executable(gameserver 
    ${BASE_SERVER_SRC}
    ${UTILS_SRC}
    ${AOI_SRC}
    ${MAIN}
)

target_link_libraries(gameserver PRIVATE pthread)# PRIVATE redis++ hiredis mariadb pthread)

# 실행 방법
# 1. 빌드 폴더로 접속
# 2. cmake .. 입력
# 3. 완료 시 cmd에서 make tcpserver 실행
