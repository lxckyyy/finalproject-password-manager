cmake_minimum_required(VERSION 3.16)
project(FinalProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

add_executable(my_app
    src/main.cpp
    src/app/AppController.cpp
    src/models/PasswordEntry.cpp
    src/security/CryptoManager.cpp
    src/storage/VaultStorage.cpp
    src/ui/VaultView.cpp
    src/ui/LoginView.cpp
    src/ui/EntryFormView.cpp
    src/utils/Validator.cpp
)

target_include_directories(my_app PRIVATE src)
target_link_libraries(my_app ${wxWidgets_LIBRARIES})
