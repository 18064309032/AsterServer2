function(add_aster_test model)
    string(TOLOWER "${model}" source)
    add_executable(${model}Test ${source}test.cpp)
    target_include_directories(${model}Test PRIVATE "${PROJECT_SOURCE_DIR}/src")
    target_link_libraries(${model}Test PRIVATE ${model} ${ARGN})
    if(MSVC)
        target_compile_options(${model}Test PRIVATE /W4 /utf-8 /permissive-)
    endif()
    add_test(NAME ${model} COMMAND ${model}Test)
endfunction()

add_aster_test(AsterError)

add_executable(AsterEventTest astereventtest.cpp)
target_include_directories(AsterEventTest PRIVATE "${PROJECT_SOURCE_DIR}/src")
if(MSVC)
    target_compile_options(AsterEventTest PRIVATE /W4 /utf-8 /permissive-)
endif()
add_test(NAME AsterEvent COMMAND AsterEventTest)

add_aster_test(AsterApplication AsterError)
add_test(NAME AsterApplicationQuit COMMAND AsterApplicationTest quit)
set_tests_properties(AsterApplication AsterApplicationQuit PROPERTIES TIMEOUT 10)
file(GLOB ASTER_TEST_DLLS "${PROJECT_SOURCE_DIR}/thirdparty/drogon/bin/*.dll")
add_custom_command(TARGET AsterApplicationTest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${ASTER_TEST_DLLS} $<TARGET_FILE_DIR:AsterApplicationTest>
    VERBATIM)

add_executable(AsterMarketEventTest astermarketeventtest.cpp)
target_include_directories(AsterMarketEventTest PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_link_libraries(AsterMarketEventTest PRIVATE AsterBar AsterInterval AsterApplication AsterError AsterTick AsterPriceLevel AsterDateTime AsterTimeZone AsterTime AsterDate)
if(MSVC)
    target_compile_options(AsterMarketEventTest PRIVATE /W4 /utf-8 /permissive-)
endif()
add_dependencies(AsterMarketEventTest AsterApplicationTest)
add_test(NAME AsterMarketEvent COMMAND AsterMarketEventTest)
set_tests_properties(AsterMarketEvent PROPERTIES TIMEOUT 10)

add_executable(AsterApplicationEventTest asterapplicationeventtest.cpp)
target_include_directories(AsterApplicationEventTest PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_link_libraries(AsterApplicationEventTest PRIVATE AsterApplication AsterError)
if(MSVC)
    target_compile_options(AsterApplicationEventTest PRIVATE /W4 /utf-8 /permissive-)
endif()
add_dependencies(AsterApplicationEventTest AsterApplicationTest)
add_test(NAME AsterApplicationEvent COMMAND AsterApplicationEventTest)
set_tests_properties(AsterApplicationEvent PROPERTIES TIMEOUT 10)

add_aster_test(AsterMdApi AsterMulticastInstrument AsterCtpAddress AsterApplication AsterError AsterTick AsterPriceLevel AsterDateTime AsterTimeZone AsterTime AsterDate)
add_dependencies(AsterMdApiTest AsterApplicationTest)
add_custom_command(TARGET AsterMdApiTest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:CTP::thostmduserapi_se> $<TARGET_FILE_DIR:AsterMdApiTest>
    VERBATIM)

# 离线测试复用生产对象文件，由测试提供行情 SDK 工厂，不链接真实行情库。
add_executable(AsterMdApiCallbackTest astermdapicallbacktest.cpp testmdapi.h testmdapi.cpp
    $<TARGET_OBJECTS:AsterMdApi>)
add_executable(AsterMdApiSessionTest astermdapisessiontest.cpp testmdapi.h testmdapi.cpp
    $<TARGET_OBJECTS:AsterMdApi>)
foreach(target IN ITEMS AsterMdApiCallbackTest AsterMdApiSessionTest)
    target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/src")
    target_include_directories(${target} SYSTEM PRIVATE "${PROJECT_SOURCE_DIR}/thirdparty/ctp")
    target_link_libraries(${target} PRIVATE AsterMulticastInstrument AsterCtpAddress AsterApplication AsterError AsterTick AsterPriceLevel
        AsterDateTime AsterTimeZone AsterTime AsterDate)
    add_dependencies(${target} AsterApplicationTest)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
    endif()
endforeach()
add_test(NAME AsterMdApiCallback COMMAND AsterMdApiCallbackTest)
add_test(NAME AsterMdApiSession COMMAND AsterMdApiSessionTest)
set_tests_properties(AsterMdApiCallback AsterMdApiSession PROPERTIES TIMEOUT 10)

add_aster_test(AsterTime)
add_aster_test(AsterDateTime AsterTimeZone AsterTime AsterDate)
add_aster_test(AsterTimeRange AsterTime)
add_aster_test(AsterTradingHours AsterTimeRange AsterTime)
add_aster_test(AsterTradingDay AsterDate)
add_aster_test(AsterTradingCalendar AsterTradingDay AsterDate)
add_aster_test(AsterExchange AsterDateTime AsterTimeZone AsterTime AsterDate)
add_aster_test(AsterProduct AsterTradingHours AsterTimeRange AsterTime)
add_aster_test(AsterInstrument AsterDate)

add_aster_test(AsterMarket AsterBar AsterInterval AsterTick AsterPriceLevel AsterExchange AsterProduct AsterInstrument AsterTradingCalendar AsterTradingDay
    AsterTradingHours AsterTimeRange AsterTimeZone AsterDateTime AsterTime AsterDate)

add_aster_test(AsterPriceLevel)
add_aster_test(AsterTick AsterPriceLevel AsterDateTime AsterTimeZone AsterTime AsterDate)

add_aster_test(AsterInterval)
add_aster_test(AsterBar AsterInterval AsterDateTime AsterTimeZone AsterTime AsterDate)

add_aster_test(AsterOrder AsterDateTime AsterTimeZone AsterTime AsterDate)
add_aster_test(AsterTrade AsterDateTime AsterTimeZone AsterTime AsterDate)
add_aster_test(AsterPosition AsterDate)
add_aster_test(AsterPositionDetail AsterDate)
add_aster_test(AsterAccount AsterDate)

add_aster_test(AsterMarginRate)
add_aster_test(AsterCommissionRate)
add_aster_test(AsterOrderRequest AsterDate)
add_aster_test(AsterOrderAction)
add_aster_test(AsterInvestor AsterDate)

add_aster_test(AsterTradingBook AsterAccount AsterOrder AsterTrade AsterPosition AsterPositionDetail AsterMarginRate
    AsterCommissionRate AsterInvestor AsterInstrument AsterDateTime AsterTimeZone AsterTime AsterDate)

add_aster_test(AsterBarBuilder AsterBar AsterTick AsterPriceLevel AsterInstrument AsterInterval AsterDateTime AsterTimeZone AsterTime
    AsterTradingCalendar AsterTradingDay AsterTradingHours AsterTimeRange AsterDate)
add_aster_test(AsterBarBuilderGroup AsterBarBuilder AsterBar AsterTick AsterPriceLevel AsterInstrument AsterInterval AsterDateTime AsterTimeZone AsterTime
    AsterTradingCalendar AsterTradingDay AsterTradingHours AsterTimeRange AsterDate)

add_executable(AsterMarketEngineTest astermarketenginetest.cpp testmdapi.h testmdapi.cpp
    $<TARGET_OBJECTS:AsterMarketEngine> $<TARGET_OBJECTS:AsterMdApi>)
target_include_directories(AsterMarketEngineTest PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_include_directories(AsterMarketEngineTest SYSTEM PRIVATE "${PROJECT_SOURCE_DIR}/thirdparty/ctp")
target_link_libraries(AsterMarketEngineTest PRIVATE AsterCtpAddress AsterMulticastInstrument AsterApplication AsterError AsterMarket AsterBarBuilderGroup AsterBarBuilder
    AsterBar AsterInterval AsterTick AsterPriceLevel AsterExchange AsterProduct AsterInstrument AsterTradingCalendar
    AsterTradingDay AsterTradingHours AsterTimeRange AsterTimeZone AsterDateTime AsterTime AsterDate)
add_dependencies(AsterMarketEngineTest AsterApplicationTest)
if(MSVC)
    target_compile_options(AsterMarketEngineTest PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()
add_test(NAME AsterMarketEngine COMMAND AsterMarketEngineTest)
set_tests_properties(AsterMarketEngine PROPERTIES TIMEOUT 10)
