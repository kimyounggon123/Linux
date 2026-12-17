cmake_minimum_required(VERSION 3.10)
project(MySignServer VERSION 1.0)

# C++17 표준 사용 설정
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# ---- 디렉터리 별로 파일 컴파일 ------
# Core
# file(GLOB DISPATCHER_SRC CONFIGURE_DEPENDS "../Core/Dispatcher/*.cpp")
# file(GLOB PACKET_SRC CONFIGURE_DEPENDS "../Core/Packet/*.cpp")
# file(GLOB PIPE_SRC CONFIGURE_DEPENDS "../Core/Pipe/*.cpp")
# file(GLOB BASE_SERVER CONFIGURE_DEPENDS "../Core/Server/*.cpp")
# file(GLOB SESSEION_SRC CONFIGURE_DEPENDS "../Core/Sessions/*.cpp")
# file(GLOB WORKER_SRC CONFIGURE_DEPENDS "../Core/Workers/*.cpp")

# #Core/Utils
# file(GLOB BUFFER_UTIL_SRC CONFIGURE_DEPENDS "../Core/Utils/Buffer/*.cpp")
# file(GLOB CONTAINOR_UTIL_SRC CONFIGURE_DEPENDS "../Core/Utils/Containor/*.cpp")
# file(GLOB THREAD_SRC CONFIGURE_DEPENDS "../Core/Utils/Thread/*.cpp")
# file(GLOB MATH_SRC CONFIGURE_DEPENDS "../Core/Utils/Math/*.cpp")

# #DB
# file(GLOB DB_DISPATCHER CONFIGURE_DEPENDS "../Database/Dispatcher/*.cpp")
# file(GLOB DB_PACKET CONFIGURE_DEPENDS "../Database/Packet*.cpp")
# file(GLOB DB_PIPE CONFIGURE_DEPENDS "../Database/Pipe*.cpp")
# file(GLOB DB_TOOL CONFIGURE_DEPENDS "../Database/Tool/*.cpp")
# file(GLOB DB_WORKER CONFIGURE_DEPENDS "../Database/*.cpp")

# # Game
# file(GLOB GAME_AGENT CONFIGURE_DEPENDS "../Game/Agent/*.cpp")
# file(GLOB GAME_AOI CONFIGURE_DEPENDS "../Game/AOI/*.cpp")
# file(GLOB GAME_DATA CONFIGURE_DEPENDS "../Game/Data/*.cpp")
# file(GLOB GAME_ENTITY CONFIGURE_DEPENDS "../Game/Entity/*.cpp")
# file(GLOB GAME_LINKER CONFIGURE_DEPENDS "../Game/ServerLinker/*.cpp")

# file(GLOB ISERVER_SRC CONFIGURE_DEPENDS "../Core/Server/*.cpp")
# file(GLOB TCP_SRC CONFIGURE_DEPENDS "Module/*.cpp")

file(GLOB_RECURSE BASE_SERVER_SRC CONFIGURE_DEPENDS "../../Core/Server/*.cpp")
file(GLOB_RECURSE UTILS_SRC CONFIGURE_DEPENDS "../../Core/Utils/*.cpp")
file(GLOB SIGN_SRC CONFIGURE_DEPENDS "*.cpp")

message(STATUS "BASE_SERVER_SRC = ${BASE_SERVER_SRC}")
message(STATUS "UTILS_SRC = ${UTILS_SRC}")
message(STATUS "SIGN_SRC = ${SIGN_SRC}")

add_executable(signserver 
    ${UTILS_SRC}
    ${BASE_SERVER_SRC}
    ${SIGN_SRC}
)

target_link_libraries(signserver PRIVATE redis++ hiredis mariadb pthread)

# 실행 방법
# 1. 빌드 폴더로 접속
# 2. cmake .. 입력
# 3. 완료 시 cmd에서 make tcpserver 실행
