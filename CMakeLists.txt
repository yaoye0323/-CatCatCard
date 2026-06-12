cmake_minimum_required(VERSION 3.28)
project(CatCatCard LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(BUILD_SHARED_LIBS "Build libraries as shared" OFF)

include(FetchContent)

# Use FetchContent to automatically download SFML from GitHub.
# To speed up repeated builds, you can set FETCHCONTENT_SOURCE_DIR_SFML
# to a local SFML source directory before the FetchContent_Declare call.
FetchContent_Declare(SFML
  GIT_REPOSITORY https://github.com/SFML/SFML.git
  GIT_TAG 3.0.1
  EXCLUDE_FROM_ALL
  SYSTEM
)
FetchContent_MakeAvailable(SFML)

add_executable(CatCatCard
  src/main.cpp
  src/Game.cpp
  src/GameMode.cpp
  src/GameFunctionMode.cpp
  src/GameFunctionCombat.cpp
  gameplay/Deck.cpp
  gameplay/FunctionCard.cpp
  gameplay/FunctionEffect.cpp
  gameplay/AI.cpp
  systems/ResourceManager.cpp
  systems/InputSystem.cpp
  systems/RenderSystem.cpp
  systems/RenderSystemHome.cpp
  systems/RenderSystemShop.cpp
  systems/RenderSystemTable.cpp
  systems/RenderSystemCards.cpp
  systems/RenderSystemUI.cpp
)

target_include_directories(CatCatCard PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_definitions(CatCatCard PRIVATE CATCATCARD_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")
target_compile_features(CatCatCard PRIVATE cxx_std_17)
target_link_libraries(CatCatCard PRIVATE SFML::Graphics SFML::Window SFML::System)

add_executable(CatCatCardRulesTest
  tests/rules_debug.cpp
  gameplay/Deck.cpp
  gameplay/FunctionCard.cpp
  gameplay/FunctionEffect.cpp
  gameplay/AI.cpp
)

target_include_directories(CatCatCardRulesTest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(CatCatCardRulesTest PRIVATE cxx_std_17)
target_link_libraries(CatCatCardRulesTest PRIVATE SFML::Graphics SFML::Window SFML::System)

if(MSVC)
  target_compile_options(CatCatCard PRIVATE /W4 /permissive-)
else()
  target_compile_options(CatCatCard PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(WIN32 AND (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")))
  target_link_libraries(CatCatCard PRIVATE -static-libgcc -static-libstdc++)
endif()
