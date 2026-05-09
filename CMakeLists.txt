cmake_minimum_required(VERSION 3.20)
project(MatchmakingSystem C)

set(CMAKE_C_STANDARD 99)

# Masaüstündeki birleşmiş klasörün yolu
set(SDL3_PATH "C:/Users/EYLÜL POLAT/Desktop/SDL3/x86_64-w64-mingw32")

# Paketleri bulması için adresleri veriyoruz
set(SDL3_DIR "${SDL3_PATH}/lib/cmake/SDL3")
set(SDL3_ttf_DIR "${SDL3_PATH}/lib/cmake/SDL3_ttf")

find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_ttf REQUIRED CONFIG)

add_executable(MatchmakingSystem main.c)

# İki kütüphaneyi de projeye bağlıyoruz
target_link_libraries(MatchmakingSystem SDL3::SDL3 SDL3_ttf::SDL3_ttf)