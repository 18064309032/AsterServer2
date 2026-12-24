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
target_link_libraries(AsterEventTest PRIVATE AsterEvents)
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
target_link_libraries(AsterMarketEventTest PRIVATE AsterApplication AsterEvents)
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

add_aster_test(AsterMdApi AsterApplication AsterEvents)
add_dependencies(AsterMdApiTest AsterApplicationTest)
add_custom_command(TARGET AsterMdApiTest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:CTP::thostmduserapi_se> $<TARGET_FILE_DIR:AsterMdApiTest>
    VERBATIM)

# 回调测试复用生产对象文件，仅在此目标中由测试提供 SDK 工厂。
add_executable(AsterMdApiCallbackTest astermdapicallbacktest.cpp $<TARGET_OBJECTS:AsterMdApi>)
target_include_directories(AsterMdApiCallbackTest PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_include_directories(AsterMdApiCallbackTest SYSTEM PRIVATE "${PROJECT_SOURCE_DIR}/thirdparty/ctp")
target_link_libraries(AsterMdApiCallbackTest PRIVATE AsterApplication AsterEvents)
add_dependencies(AsterMdApiCallbackTest AsterApplicationTest)
if(MSVC)
    target_compile_options(AsterMdApiCallbackTest PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()
add_test(NAME AsterMdApiCallback COMMAND AsterMdApiCallbackTest)
set_tests_properties(AsterMdApiCallback PROPERTIES TIMEOUT 10)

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
