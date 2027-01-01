# SPDX-FileCopyrightText: none
# SPDX-License-Identifier: BSD-3-Clause
include(ECMAddTests)

find_package(
    Qt6
    ${QT_REQUIRED_VERSION}
    CONFIG
    REQUIRED
    COMPONENTS
        Test
        Widgets
)

add_subdirectory(messagetests)

set(EXECUTABLE_OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR})

include_directories(
    ${CMAKE_SOURCE_DIR}/serializers
    ${CMAKE_BINARY_DIR}/serializers
)

# for racetest
set(requester_exe_string "QLatin1StringView( \\\"${CMAKE_CURRENT_BINARY_DIR}/requester\\\")")
add_definitions(-DREQUESTER_EXE="${requester_exe_string}")

#macro(add_akonadi_isolated_test _source)
#  kconfig_add_kcfg_files( _srcList ../src/specialmailcollectionssettings.kcfgc)

### TODO: add the necessary API in SpecialCollections
#add_akonadi_isolated_test(SOURCE localfolderstest.cpp LINK_LIBRARIES "KF6::ConfigGui;KF6::AkonadiMime;KF6::I18n")
#add_akonadi_isolated_test(SOURCE localfoldersrequestjobtest.cpp LINK_LIBRARIES "KF6::ConfigGui;KF6::AkonadiMime;KF6::I18n")

# TODO: debug and fix this test
#add_akonadi_isolated_test(racetest.cpp)

add_subdirectory(benchmarker)

ecm_add_test(mailserializerplugintest.cpp ${CMAKE_BINARY_DIR}/serializers/akonadi_serializer_mail_debug.cpp
    LINK_LIBRARIES KPim6::AkonadiMime KPim6::AkonadiCore KPim6::AkonadiPrivate KF6::Mime Qt::Test
    TEST_NAME mailserializerplugintest
)
ecm_add_test(mailserializertest.cpp
    ${CMAKE_SOURCE_DIR}/serializers/akonadi_serializer_mail.cpp
    ${CMAKE_BINARY_DIR}/serializers/akonadi_serializer_mail_debug.cpp
    LINK_LIBRARIES KPim6::AkonadiMime KPim6::AkonadiCore KPim6::AkonadiPrivate KF6::Mime Qt::Test
    TEST_NAME mailserializertest
)
ecm_add_test(newmailnotifierattributetest.cpp newmailnotifierattributetest.h
    LINK_LIBRARIES KPim6::AkonadiMime KPim6::AkonadiCore Qt::Test
    TEST_NAME newmailnotifierattributetest
)
ecm_add_test(imapaclattributetest.cpp imapaclattributetest.h
    LINK_LIBRARIES KPim6::AkonadiMime KPim6::AkonadiCore KPim6::IMAP Qt::Test
    TEST_NAME imapaclattributetest
)
ecm_add_test(pop3resourceattributetest.cpp pop3resourceattributetest.h
    LINK_LIBRARIES KPim6::AkonadiMime KPim6::AkonadiCore Qt::Test
    TEST_NAME pop3resourceattributetest
)
ecm_add_test(addressattributetest.cpp addressattributetest.h
    LINK_LIBRARIES KPim6::AkonadiMime KPim6::AkonadiCore Qt::Test
    TEST_NAME addressattributetest
)

ecm_add_test(mdnstateattributetest.cpp mdnstateattributetest.h
    LINK_LIBRARIES KPim6::AkonadiMime KPim6::AkonadiCore Qt::Test
    TEST_NAME mdnstateattributetest
)

if(ENABLE_PCH)
    target_precompile_headers(
        addressattributetest
        PRIVATE
            <QDebug>
            <QTest>
            <Akonadi/Attribute>
    )
    target_precompile_headers(imapaclattributetest REUSE_FROM addressattributetest)
    target_precompile_headers(mailserializerplugintest REUSE_FROM addressattributetest)
    target_precompile_headers(mailserializertest REUSE_FROM addressattributetest)
    target_precompile_headers(mdnstateattributetest REUSE_FROM addressattributetest)
    target_precompile_headers(newmailnotifierattributetest REUSE_FROM addressattributetest)
    target_precompile_headers(pop3resourceattributetest REUSE_FROM addressattributetest)
endif()
