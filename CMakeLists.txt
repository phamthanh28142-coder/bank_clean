cmake_minimum_required(VERSION 3.16)
project(BankBasic LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(bank_core src/Money.cpp src/Account.cpp src/Customer.cpp src/Card.cpp
    src/Transaction.cpp src/CustomerManager.cpp src/TransactionLog.cpp src/BankReport.cpp src/Bank.cpp src/FileStorage.cpp src/Menu.cpp)
target_include_directories(bank_core PUBLIC include)
if(MSVC)
    target_compile_options(bank_core PUBLIC /W4 /utf-8)
else()
    target_compile_options(bank_core PUBLIC -Wall -Wextra -Wpedantic)
endif()
add_executable(bank src/main.cpp)
target_link_libraries(bank PRIVATE bank_core)
include(CTest)
if(BUILD_TESTING)
    foreach(name test_accounts test_transactions test_storage test_bank_integrity)
        add_executable(${name} tests/${name}.cpp)
        target_link_libraries(${name} PRIVATE bank_core)
        add_test(NAME ${name} COMMAND ${name})
    endforeach()
    add_test(NAME test_repay_menu COMMAND ${CMAKE_COMMAND}
        -DBANK=$<TARGET_FILE:bank>
        -DDEMO=${CMAKE_CURRENT_SOURCE_DIR}/data/bank_data_demo.txt
        -DWORK=${CMAKE_CURRENT_BINARY_DIR}/repay_menu_test
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_repay_menu.cmake)
    add_test(NAME test_cancel_withdraw_menu COMMAND ${CMAKE_COMMAND}
        -DBANK=$<TARGET_FILE:bank>
        -DDEMO=${CMAKE_CURRENT_SOURCE_DIR}/data/bank_data_demo.txt
        -DWORK=${CMAKE_CURRENT_BINARY_DIR}/cancel_withdraw_menu_test
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_cancel_withdraw_menu.cmake)
endif()