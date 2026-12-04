cmake_minimum_required(VERSION 3.16)
project(BankOOP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# ------------------------------------------------------------------
# Thu vien loi: toan bo lop nghiep vu (khong gom main.cpp / demo.cpp)
# ------------------------------------------------------------------
add_library(bank_core STATIC
    src/common/Money.cpp
    src/common/Enums.cpp
    src/common/BankException.cpp

    src/event/AccountObserver.cpp

    src/customer/Customer.cpp

    src/account/Account.cpp
    src/account/AccountTypes.cpp
    src/account/InterestStrategy.cpp

    src/card/Card.cpp

    src/transaction/Transaction.cpp
    src/transaction/Transactions.cpp

    src/repository/AccountRepository.cpp
    src/repository/CardRepository.cpp

    src/service/Bank.cpp
    src/service/AccountFactory.cpp
    src/service/CardFactory.cpp

    src/ledger/TransactionLog.cpp
    src/ledger/StatementPrinter.cpp

    src/storage/FileStorage.cpp

    src/presentation/Menu.cpp
)

target_include_directories(bank_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(bank_core PUBLIC /W4 /utf-8)
else()
    target_compile_options(bank_core PUBLIC -Wall -Wextra)
endif()

# ------------------------------------------------------------------
# Chuong trinh chinh (menu console)
# ------------------------------------------------------------------
add_executable(bank src/main.cpp)
target_link_libraries(bank PRIVATE bank_core)

# Ba file test độc lập; không liên kết nhiều hàm main vào bank.exe.
include(CTest)
if(BUILD_TESTING)
    foreach(test_name test_chuyen_tien test_ngoai_le test_sao_ke)
        add_executable(${test_name} tests/${test_name}.cpp)
        target_link_libraries(${test_name} PRIVATE bank_core)
        add_test(NAME ${test_name} COMMAND ${test_name})
    endforeach()
endif()