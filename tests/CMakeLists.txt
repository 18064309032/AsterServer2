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
add_aster_test(AsterFensUserInfo)
add_aster_test(AsterFrontInfo AsterCtpAddress)
add_aster_test(AsterUserSystemInfo AsterCtpFields AsterTime)
add_aster_test(AsterLoginRequest AsterCtpFields AsterDate)
add_aster_test(AsterLoginResponse AsterCtpFields AsterDate AsterTime)
add_aster_test(AsterSettlementInfo AsterCtpFields AsterDate)
add_aster_test(AsterSettlementConfirm AsterCtpFields AsterDate AsterTime)
add_aster_test(AsterOrderActionReport AsterOrderAction AsterDate AsterTime)
add_aster_test(AsterExecOrder AsterExecOrderRequest AsterDate AsterTime AsterCtpFields)
add_aster_test(AsterQuote AsterQuoteRequest AsterDate AsterTime AsterCtpFields)
add_aster_test(AsterOptionSelfClose AsterOptionSelfCloseRequest AsterDate AsterTime AsterCtpFields)
add_aster_test(AsterCombinationAction AsterCombinationRequest AsterDate AsterCtpFields)
add_aster_test(AsterTradingCode AsterCtpFields)
add_aster_test(AsterMarginRateAdjustment AsterCtpFields)
add_aster_test(AsterOrderFeeRate AsterCtpFields)
add_aster_test(AsterExchangeRate AsterCtpFields)
add_aster_test(AsterInvestUnit AsterCtpFields)
add_aster_test(AsterBrokerTradingParams AsterCtpFields)
add_aster_test(AsterCombinedPositionDetail AsterDate AsterCtpFields)
add_aster_test(AsterInvestorProductGroupMargin AsterDate AsterCtpFields)
add_aster_test(AsterBankTransfer AsterDate AsterTime AsterError AsterCtpFields)
add_aster_test(AsterSpbmParameter AsterDate AsterCtpFields)
add_aster_test(AsterSpbmMarginDetail AsterCtpFields)
add_aster_test(AsterSpmmCommodityMargin AsterCtpFields)
add_aster_test(AsterSpmmGroupMargin AsterCtpFields)
add_aster_test(AsterRcamsParameter AsterDate AsterCtpFields)
add_aster_test(AsterRcamsCombinationPosition AsterCtpFields)
add_aster_test(AsterRcamsProductMargin AsterCtpFields)
add_aster_test(AsterRuleParameter AsterDate AsterCtpFields)
add_aster_test(AsterRuleProductMargin AsterCtpFields)
add_aster_test(AsterExecOrderRequest AsterCtpFields)
add_aster_test(AsterExecOrderAction AsterCtpFields)
add_aster_test(AsterQuoteRequest AsterCtpFields)
add_aster_test(AsterQuoteAction AsterCtpFields)
add_aster_test(AsterBatchOrderAction AsterCtpFields)
add_aster_test(AsterOptionSelfCloseRequest AsterCtpFields)
add_aster_test(AsterOptionSelfCloseAction AsterCtpFields)
add_aster_test(AsterCombinationRequest AsterCtpFields)
add_aster_test(AsterOptionCostQuery AsterCtpFields)
add_aster_test(AsterBankTransferRequest AsterCtpFields AsterDate AsterTime)
add_aster_test(AsterBankBalanceRequest AsterCtpFields AsterDate AsterTime)
add_aster_test(AsterInstrumentQuery AsterCtpFields)
add_aster_test(AsterTdConfig AsterDate AsterCtpConfig AsterCtpAddress AsterFensUserInfo AsterError)
add_aster_test(AsterMdConfig AsterCtpConfig AsterCtpAddress AsterFensUserInfo AsterError)
add_executable(AsterJsonConfigTest asterjsonconfigtest.cpp)
target_include_directories(AsterJsonConfigTest PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_link_libraries(AsterJsonConfigTest PRIVATE AsterMdConfig AsterTdConfig AsterCtpConfig
    AsterCtpAddress AsterFensUserInfo AsterDate AsterError)
if(MSVC)
    target_compile_options(AsterJsonConfigTest PRIVATE /W4 /utf-8 /permissive-)
endif()
add_test(NAME AsterJsonConfig COMMAND AsterJsonConfigTest "${PROJECT_SOURCE_DIR}/config/asterserver.json")
add_custom_command(TARGET AsterFensUserInfoTest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:AsterDependency::jsoncpp> $<TARGET_FILE_DIR:AsterFensUserInfoTest>
    VERBATIM)
add_dependencies(AsterJsonConfigTest AsterFensUserInfoTest)
add_dependencies(AsterMdConfigTest AsterFensUserInfoTest)
add_dependencies(AsterTdConfigTest AsterFensUserInfoTest)

add_aster_test(AsterEvent)
add_executable(AsterTradeEventTest astertradeeventtest.cpp)
target_link_libraries(AsterTradeEventTest PRIVATE AsterEvent)
if(MSVC)
    target_compile_options(AsterTradeEventTest PRIVATE /W4 /utf-8 /permissive-)
endif()
add_test(NAME AsterTradeEvent COMMAND AsterTradeEventTest)
add_executable(AsterTdBusinessEventTest astertdbusinesseventtest.cpp)
target_link_libraries(AsterTdBusinessEventTest PRIVATE AsterEvent)
if(MSVC)
    target_compile_options(AsterTdBusinessEventTest PRIVATE /W4 /utf-8 /permissive-)
endif()
add_test(NAME AsterTdBusinessEvent COMMAND AsterTdBusinessEventTest)
add_aster_test(AsterEventEngine)
file(GENERATE OUTPUT "$<TARGET_FILE_DIR:AsterEventEngineTest>/config/asterserver.json"
    INPUT "${CMAKE_CURRENT_SOURCE_DIR}/config/asterserver.json")
set_tests_properties(AsterEventEngine PROPERTIES WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
add_test(NAME AsterEventEngineQuit COMMAND AsterEventEngineTest quit)
set_tests_properties(AsterEventEngine AsterEventEngineQuit PROPERTIES TIMEOUT 10)
file(GLOB ASTER_TEST_DLLS "${PROJECT_SOURCE_DIR}/thirdparty/drogon/bin/*.dll")
add_custom_command(TARGET AsterEventEngineTest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${ASTER_TEST_DLLS} $<TARGET_FILE_DIR:AsterEventEngineTest>
    VERBATIM)

add_executable(AsterMarketEventTest astermarketeventtest.cpp)
target_link_libraries(AsterMarketEventTest PRIVATE AsterEventEngine)
if(MSVC)
    target_compile_options(AsterMarketEventTest PRIVATE /W4 /utf-8 /permissive-)
endif()
add_dependencies(AsterMarketEventTest AsterEventEngineTest)
add_test(NAME AsterMarketEvent COMMAND AsterMarketEventTest)
set_tests_properties(AsterMarketEvent PROPERTIES TIMEOUT 10)

add_aster_test(AsterMdApi AsterMdConfig AsterCtpConfig AsterFensUserInfo AsterMulticastInstrument AsterCtpAddress AsterEventEngine AsterError AsterTick AsterPriceLevel AsterDateTime AsterTimeZone AsterTime AsterDate)
add_dependencies(AsterMdApiTest AsterEventEngineTest)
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
    target_link_libraries(${target} PRIVATE AsterMulticastInstrument AsterMdConfig AsterCtpConfig AsterFensUserInfo AsterCtpAddress AsterEventEngine AsterError AsterTick AsterPriceLevel
        AsterDateTime AsterTimeZone AsterTime AsterDate)
    add_dependencies(${target} AsterEventEngineTest)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
    endif()
endforeach()
add_test(NAME AsterMdApiCallback COMMAND AsterMdApiCallbackTest)
add_test(NAME AsterMdApiSession COMMAND AsterMdApiSessionTest)
set_tests_properties(AsterMdApiCallback AsterMdApiSession PROPERTIES TIMEOUT 10)

add_aster_test(AsterTime)
add_aster_test(AsterDateTime AsterTimeZone AsterTime AsterDate)
add_aster_test(AsterDateTimeRange AsterDateTime AsterTimeZone AsterTime AsterDate)
add_aster_test(AsterTimeRange AsterTime)
add_aster_test(AsterTradingHours AsterTimeRange AsterDateTimeRange AsterTradingDay AsterDateTime AsterTimeZone AsterTime AsterDate)
add_aster_test(AsterTradingDay AsterDate)
add_aster_test(AsterTradingCalendar AsterTradingDay AsterDate)
add_aster_test(AsterExchange AsterDateTime AsterTimeZone AsterTime AsterDate)
add_aster_test(AsterProduct AsterTradingHours AsterTimeRange AsterDateTimeRange AsterTradingDay AsterDateTime AsterTimeZone AsterTime AsterDate)
add_aster_test(AsterInstrument AsterDate)

add_aster_test(AsterMarket AsterBar AsterInterval AsterTick AsterPriceLevel AsterExchange AsterProduct AsterInstrument AsterTradingCalendar AsterTradingDay
    AsterTradingHours AsterTimeRange AsterDateTimeRange AsterTimeZone AsterDateTime AsterTime AsterDate)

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
    AsterTradingCalendar AsterTradingDay AsterTradingHours AsterTimeRange AsterDateTimeRange AsterDate)
add_aster_test(AsterBarBuilderGroup AsterBarBuilder AsterBar AsterTick AsterPriceLevel AsterInstrument AsterInterval AsterDateTime AsterTimeZone AsterTime
    AsterTradingCalendar AsterTradingDay AsterTradingHours AsterTimeRange AsterDateTimeRange AsterDate)

add_executable(AsterMarketEngineTest astermarketenginetest.cpp testmdapi.h testmdapi.cpp
    $<TARGET_OBJECTS:AsterMarketEngine> $<TARGET_OBJECTS:AsterMdApi>)
target_include_directories(AsterMarketEngineTest PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_include_directories(AsterMarketEngineTest SYSTEM PRIVATE "${PROJECT_SOURCE_DIR}/thirdparty/ctp")
target_link_libraries(AsterMarketEngineTest PRIVATE AsterMdConfig AsterCtpConfig AsterFensUserInfo AsterCtpAddress AsterMulticastInstrument AsterEventEngine AsterError AsterMarket AsterBarBuilderGroup AsterBarBuilder
    AsterBar AsterInterval AsterTick AsterPriceLevel AsterExchange AsterProduct AsterInstrument AsterTradingCalendar
    AsterTradingDay AsterTradingHours AsterTimeRange AsterDateTimeRange AsterTimeZone AsterDateTime AsterTime AsterDate)
add_dependencies(AsterMarketEngineTest AsterEventEngineTest)
if(MSVC)
    target_compile_options(AsterMarketEngineTest PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()
add_test(NAME AsterMarketEngine COMMAND AsterMarketEngineTest)
add_test(NAME AsterMarketEngineInitFailure COMMAND AsterMarketEngineTest init-failure)
set_tests_properties(AsterMarketEngine AsterMarketEngineInitFailure PROPERTIES TIMEOUT 10)

add_executable(AsterTdApiCallbackTest astertdapicallbacktest.cpp)
target_include_directories(AsterTdApiCallbackTest PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_link_libraries(AsterTdApiCallbackTest PRIVATE AsterTdApi AsterEventEngine AsterInvestor AsterError
    AsterDateTime AsterTimeZone AsterDate AsterTime AsterAccount AsterPosition AsterPositionDetail AsterOrder AsterTrade
    AsterLoginResponse AsterSettlementInfo AsterSettlementConfirm AsterOrderActionReport
    AsterTdConfig AsterCtpConfig AsterCtpAddress AsterFensUserInfo AsterFrontInfo AsterInstrumentQuery
    AsterOrderRequest AsterOrderAction AsterCtpFields AsterUserSystemInfo AsterExecOrderRequest AsterExecOrderAction
    AsterQuoteRequest AsterQuoteAction AsterBatchOrderAction AsterOptionSelfCloseRequest AsterOptionSelfCloseAction
    AsterCombinationRequest AsterOptionCostQuery AsterBankTransferRequest AsterBankBalanceRequest)
add_dependencies(AsterTdApiCallbackTest AsterEventEngineTest)
if(MSVC)
    target_compile_options(AsterTdApiCallbackTest PRIVATE /bigobj /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()
add_custom_command(TARGET AsterTdApiCallbackTest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:CTP::thosttraderapi_se> $<TARGET_FILE_DIR:AsterTdApiCallbackTest>
    VERBATIM)
add_test(NAME AsterTdApiCallback COMMAND AsterTdApiCallbackTest)
set_tests_properties(AsterTdApiCallback PROPERTIES TIMEOUT 10)
