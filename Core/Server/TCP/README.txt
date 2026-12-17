
실행 g++ -std=c++17 -o myserver $(find . -name "*.cpp" ! -path "./UDP*") -lredis++ -lhiredis -pthread
