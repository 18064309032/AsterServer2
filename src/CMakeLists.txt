add_library(AsterError OBJECT astererror.h astererror.cpp)
if(MSVC)
    target_compile_options(AsterError PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterFensUserInfo OBJECT asterfensuserinfo.h asterfensuserinfo.cpp)
if(MSVC)
    target_compile_options(AsterFensUserInfo PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterDate OBJECT asterdate.h asterdate.cpp)
if(MSVC)
    target_compile_options(AsterDate PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterTime OBJECT astertime.h astertime.cpp)
if(MSVC)
    target_compile_options(AsterTime PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterTimeRange OBJECT astertimerange.h astertimerange.cpp)
if(MSVC)
    target_compile_options(AsterTimeRange PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterTradingHours OBJECT astertradinghours.h astertradinghours.cpp)
if(MSVC)
    target_compile_options(AsterTradingHours PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterTradingDay OBJECT astertradingday.h astertradingday.cpp)
add_library(AsterTradingCalendar OBJECT astertradingcalendar.h astertradingcalendar.cpp)
if(MSVC)
    target_compile_options(AsterTradingDay PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
    target_compile_options(AsterTradingCalendar PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterTimeZone OBJECT astertypedef.h astertimezone.h astertimezone.cpp
    astertimezoneoffset.h astertimezoneoffset.cpp)
if(MSVC)
    target_compile_options(AsterTimeZone PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterDateTime OBJECT asterdatetime.h asterdatetime.cpp)
add_library(AsterDateTimeRange OBJECT asterdatetimerange.h asterdatetimerange.cpp)
if(MSVC)
    target_compile_options(AsterDateTime PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
    target_compile_options(AsterDateTimeRange PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterExchange OBJECT asterexchange.h asterexchange.cpp)
if(MSVC)
    target_compile_options(AsterExchange PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterInstrument OBJECT asterinstrument.h asterinstrument.cpp)
if(MSVC)
    target_compile_options(AsterInstrument PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterMulticastInstrument OBJECT astermulticastinstrument.h astermulticastinstrument.cpp)
if(MSVC)
    target_compile_options(AsterMulticastInstrument PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterMarginRate OBJECT astermarginrate.h astermarginrate.cpp)
if(MSVC)
    target_compile_options(AsterMarginRate PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterCommissionRate OBJECT astercommissionrate.h astercommissionrate.cpp)
if(MSVC)
    target_compile_options(AsterCommissionRate PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterOrderRequest OBJECT asterorderrequest.h asterorderrequest.cpp)
if(MSVC)
    target_compile_options(AsterOrderRequest PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterOrderAction OBJECT asterorderaction.h asterorderaction.cpp)
if(MSVC)
    target_compile_options(AsterOrderAction PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterBarBuilderGroup OBJECT asterbarbuildergroup.h asterbarbuildergroup.cpp)
if(MSVC)
    target_compile_options(AsterBarBuilderGroup PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterBarBuilder OBJECT asterbarbuilder.h asterbarbuilder.cpp)
if(MSVC)
    target_compile_options(AsterBarBuilder PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterTradingBook OBJECT astertradingbook.h astertradingbook.cpp)
if(MSVC)
    target_compile_options(AsterTradingBook PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterInvestor OBJECT asterinvestor.h asterinvestor.cpp)
if(MSVC)
    target_compile_options(AsterInvestor PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterAccount OBJECT asteraccount.h asteraccount.cpp)
if(MSVC)
    target_compile_options(AsterAccount PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterPositionDetail OBJECT asterpositiondetail.h asterpositiondetail.cpp)
if(MSVC)
    target_compile_options(AsterPositionDetail PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterPosition OBJECT asterposition.h asterposition.cpp)
if(MSVC)
    target_compile_options(AsterPosition PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterTrade OBJECT astertrade.h astertrade.cpp)
if(MSVC)
    target_compile_options(AsterTrade PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterOrder OBJECT asterorder.h asterorder.cpp)
if(MSVC)
    target_compile_options(AsterOrder PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterBar OBJECT asterbar.h asterbar.cpp)
if(MSVC)
    target_compile_options(AsterBar PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterInterval OBJECT asterinterval.h asterinterval.cpp)
if(MSVC)
    target_compile_options(AsterInterval PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterTick OBJECT astertick.h astertick.cpp)
if(MSVC)
    target_compile_options(AsterTick PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterPriceLevel OBJECT asterpricelevel.h asterpricelevel.cpp)
if(MSVC)
    target_compile_options(AsterPriceLevel PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterMarket OBJECT astermarket.h astermarket.cpp)
if(MSVC)
    target_compile_options(AsterMarket PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterProduct OBJECT asterproduct.h asterproduct.cpp)
if(MSVC)
    target_compile_options(AsterProduct PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterEvent STATIC
    asterevent.h asterevent.cpp
    events/system/asterstartevent.h events/system/asterstartevent.cpp
    events/system/asterstopevent.h events/system/asterstopevent.cpp
    events/ctp/asterctpstateevent.h events/ctp/asterctpstateevent.cpp
    events/market/astermarketstateevent.h events/market/astermarketstateevent.cpp
    events/market/astermarketerrorevent.h events/market/astermarketerrorevent.cpp
    events/market/astertickevent.h events/market/astertickevent.cpp
    events/market/asterbarevent.h events/market/asterbarevent.cpp
    events/market/astermaininstrumentevent.h events/market/astermaininstrumentevent.cpp
    events/data/asterdatastateevent.h events/data/asterdatastateevent.cpp
    events/data/asterdataerrorevent.h events/data/asterdataerrorevent.cpp
    events/data/asterconfigevent.h events/data/asterconfigevent.cpp
    events/data/asterinstrumentevent.h events/data/asterinstrumentevent.cpp
    events/data/asterproductevent.h events/data/asterproductevent.cpp
    events/data/asterexchangeevent.h events/data/asterexchangeevent.cpp
    events/data/astercalendarevent.h events/data/astercalendarevent.cpp
    events/market/astertradingdayevent.h events/market/astertradingdayevent.cpp
    events/market/asterinstrumentstatusevent.h events/market/asterinstrumentstatusevent.cpp
    events/trade/astertradeerrorevent.h events/trade/astertradeerrorevent.cpp
    events/trade/asterorderevent.h events/trade/asterorderevent.cpp
    events/trade/asterordererrorevent.h events/trade/asterordererrorevent.cpp
    events/trade/astertradeevent.h events/trade/astertradeevent.cpp
    events/account/asteraccountevent.h events/account/asteraccountevent.cpp
    events/account/asterpositionevent.h events/account/asterpositionevent.cpp
    events/account/asterpositiondetailevent.h events/account/asterpositiondetailevent.cpp
    events/indicator/asterindicatorstateevent.h events/indicator/asterindicatorstateevent.cpp
    events/indicator/asterindicatorerrorevent.h events/indicator/asterindicatorerrorevent.cpp
    events/indicator/asterindicatorevent.h events/indicator/asterindicatorevent.cpp
    events/strategy/asterstrategystateevent.h events/strategy/asterstrategystateevent.cpp
    events/strategy/asterstrategyerrorevent.h events/strategy/asterstrategyerrorevent.cpp
    events/strategy/asterstrategydecisionevent.h events/strategy/asterstrategydecisionevent.cpp
    events/strategy/asterstrategypositionevent.h events/strategy/asterstrategypositionevent.cpp
    events/risk/asterriskstateevent.h events/risk/asterriskstateevent.cpp
    events/risk/asterriskerrorevent.h events/risk/asterriskerrorevent.cpp
    events/risk/asterrisklimitevent.h events/risk/asterrisklimitevent.cpp)
target_include_directories(AsterEvent PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(AsterEvent PRIVATE
    AsterError AsterTick AsterPriceLevel AsterBar AsterInterval AsterDateTime AsterTimeZone AsterTime AsterDate
    AsterInstrument AsterProduct AsterExchange AsterTradingCalendar AsterTradingDay AsterTradingHours AsterTimeRange AsterDateTimeRange
    AsterOrder AsterTrade AsterAccount AsterPosition AsterPositionDetail)
if(MSVC)
    target_compile_options(AsterEvent PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterEventEngine OBJECT astereventengine.h astereventengine.cpp)
target_link_libraries(AsterEventEngine PUBLIC AsterEvent AsterDependency::drogon)
if(MSVC)
    target_compile_options(AsterEventEngine PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterMarketEngine OBJECT astermarketengine.h astermarketengine.cpp)
target_link_libraries(AsterMarketEngine PRIVATE AsterEventEngine AsterMarket AsterBarBuilderGroup AsterMdApi)
if(MSVC)
    target_compile_options(AsterMarketEngine PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterCtpAddress OBJECT asterctpaddress.h asterctpaddress.cpp)
target_link_libraries(AsterCtpAddress PUBLIC ws2_32)
if(MSVC)
    target_compile_options(AsterCtpAddress PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

# 交易接入的请求及结果模型不依赖 CTP SDK。
foreach(model IN ITEMS AsterCtpFields AsterFrontInfo AsterUserSystemInfo AsterLoginRequest
        AsterExecOrderRequest AsterExecOrderAction AsterQuoteRequest AsterQuoteAction AsterBatchOrderAction
        AsterOptionSelfCloseRequest AsterOptionSelfCloseAction AsterCombinationRequest AsterOptionCostQuery
        AsterBankTransferRequest AsterBankBalanceRequest AsterInstrumentQuery)
    string(TOLOWER "${model}" source)
    add_library(${model} OBJECT ${source}.h ${source}.cpp)
    if(MSVC)
        target_compile_options(${model} PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
    endif()
endforeach()
target_link_libraries(AsterFrontInfo PRIVATE AsterCtpAddress)
target_link_libraries(AsterUserSystemInfo PRIVATE AsterCtpFields AsterTime)
target_link_libraries(AsterLoginRequest PRIVATE AsterCtpFields AsterDate)
target_link_libraries(AsterExecOrderRequest PRIVATE AsterCtpFields)
target_link_libraries(AsterExecOrderAction PRIVATE AsterCtpFields)
target_link_libraries(AsterQuoteRequest PRIVATE AsterCtpFields)
target_link_libraries(AsterQuoteAction PRIVATE AsterCtpFields)
target_link_libraries(AsterBatchOrderAction PRIVATE AsterCtpFields)
target_link_libraries(AsterOptionSelfCloseRequest PRIVATE AsterCtpFields)
target_link_libraries(AsterOptionSelfCloseAction PRIVATE AsterCtpFields)
target_link_libraries(AsterCombinationRequest PRIVATE AsterCtpFields)
target_link_libraries(AsterOptionCostQuery PRIVATE AsterCtpFields)
target_link_libraries(AsterBankTransferRequest PRIVATE AsterCtpFields AsterDate AsterTime)
target_link_libraries(AsterBankBalanceRequest PRIVATE AsterCtpFields AsterDate AsterTime)
target_link_libraries(AsterInstrumentQuery PRIVATE AsterCtpFields)

add_library(AsterCtpConfig OBJECT asterctpconfig.h asterctpconfig.cpp)
target_link_libraries(AsterCtpConfig PRIVATE AsterCtpAddress AsterFensUserInfo AsterError)

add_library(AsterTdConfig OBJECT astertdconfig.h astertdconfig.cpp)
target_link_libraries(AsterTdConfig PRIVATE AsterDate AsterCtpConfig AsterCtpAddress AsterFensUserInfo AsterError)

add_library(AsterMdConfig OBJECT astermdconfig.h astermdconfig.cpp)
target_link_libraries(AsterMdConfig PRIVATE AsterCtpConfig AsterCtpAddress AsterFensUserInfo AsterError)
foreach(target IN ITEMS AsterFensUserInfo AsterCtpConfig AsterMdConfig AsterTdConfig)
    target_link_libraries(${target} PUBLIC AsterDependency::jsoncpp)
endforeach()
if(MSVC)
    target_compile_options(AsterCtpConfig PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
    target_compile_options(AsterTdConfig PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
    target_compile_options(AsterMdConfig PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterMdApi OBJECT astermdspi.h astermdapi.h astermdapi.cpp)
target_link_libraries(AsterMdApi PUBLIC CTP::thostmduserapi_se PRIVATE AsterEventEngine AsterMdConfig AsterCtpConfig AsterFensUserInfo AsterCtpAddress AsterMulticastInstrument)
if(MSVC)
    target_compile_options(AsterMdApi PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterTdApi OBJECT astertdapi.h astertdapi.cpp)
target_link_libraries(AsterTdApi PUBLIC CTP::thosttraderapi_se PRIVATE
    AsterTdConfig AsterCtpConfig AsterCtpAddress AsterFensUserInfo AsterFrontInfo AsterInstrumentQuery
    AsterOrderRequest AsterOrderAction AsterDate AsterTime AsterError
    AsterCtpFields AsterUserSystemInfo AsterExecOrderRequest AsterExecOrderAction
    AsterQuoteRequest AsterQuoteAction AsterBatchOrderAction AsterOptionSelfCloseRequest
    AsterOptionSelfCloseAction AsterCombinationRequest AsterOptionCostQuery
    AsterBankTransferRequest AsterBankBalanceRequest)
if(MSVC)
    target_compile_options(AsterTdApi PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")
    message(STATUS "AsterServer: add src/main.cpp and reconfigure to enable the executable.")
    return()
endif()

add_executable(AsterServer main.cpp)

target_include_directories(AsterServer PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")


target_link_libraries(AsterServer PRIVATE
    AsterDateTimeRange
    AsterMarginRate AsterCommissionRate AsterOrderRequest AsterOrderAction AsterInvestor AsterTradingBook AsterBarBuilder AsterBarBuilderGroup
    AsterEventEngine AsterMdConfig AsterCtpConfig AsterFensUserInfo AsterCtpAddress AsterMulticastInstrument AsterMdApi AsterTdApi AsterTdConfig AsterCtpFields AsterFrontInfo AsterUserSystemInfo AsterLoginRequest AsterExecOrderRequest AsterExecOrderAction AsterQuoteRequest AsterQuoteAction AsterBatchOrderAction AsterOptionSelfCloseRequest AsterOptionSelfCloseAction AsterCombinationRequest AsterOptionCostQuery AsterBankTransferRequest AsterBankBalanceRequest AsterInstrumentQuery AsterMarketEngine AsterError AsterAccount AsterPositionDetail AsterPosition AsterTrade AsterOrder AsterBar AsterInterval AsterTick AsterPriceLevel AsterMarket AsterInstrument AsterProduct AsterExchange AsterDate AsterTime AsterTimeRange AsterTradingHours AsterTradingDay AsterTradingCalendar AsterTimeZone AsterDateTime AsterDependency::drogon CTP::thostmduserapi_se CTP::thosttraderapi_se)

add_custom_command(TARGET AsterServer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:CTP::thostmduserapi_se>
        $<TARGET_FILE:CTP::thosttraderapi_se>
        $<TARGET_FILE_DIR:AsterServer>
    VERBATIM)

if(MSVC)
    target_compile_options(AsterServer PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_custom_target(AsterConfigFiles ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/config"
        "$<TARGET_FILE_DIR:AsterServer>/config"
    VERBATIM)
add_dependencies(AsterConfigFiles AsterServer)

file(GLOB ASTER_DEPENDENCY_DLLS "${PROJECT_SOURCE_DIR}/thirdparty/drogon/bin/*.dll")
add_custom_command(TARGET AsterServer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${ASTER_DEPENDENCY_DLLS}
        $<TARGET_FILE_DIR:AsterServer>
    VERBATIM)
