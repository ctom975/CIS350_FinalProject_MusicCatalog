cmake_minimum_required(VERSION 3.10)
project(CIS350_MusicCatalog)

# C++ 20 or higher is required
set(CMAKE_CXX_STANDARD 20)

# Get all source files
set(SOURCES
    CIS350_MusicCatalog/CIS350_MusicCatalog.cpp
    CIS350_MusicCatalog/Excerpt.cpp
    CIS350_MusicCatalog/AVLNode.cpp
    CIS350_MusicCatalog/AVLTree.cpp
    CIS350_MusicCatalog/HashMap.cpp
    CIS350_MusicCatalog/Logger.cpp
    CIS350_MusicCatalog/Timer.cpp
    CIS350_MusicCatalog/TableGenerator.cpp
)

# Add executable
add_executable(cis350_musiccatalog ${SOURCES})