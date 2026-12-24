add_library(AsterError OBJECT astererror.h astererror.cpp)
if(MSVC)
    target_compile_options(AsterError PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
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
if(MSVC)
    target_compile_options(AsterDateTime PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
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

add_library(AsterApplication OBJECT astereventkey.h asterevent.h asterapplication.h asterapplication.cpp)
target_link_libraries(AsterApplication PUBLIC AsterDependency::drogon)
if(MSVC)
    target_compile_options(AsterApplication PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterMarketEngine OBJECT astermarketengine.h astermarketengine.cpp)
target_link_libraries(AsterMarketEngine PRIVATE AsterApplication AsterMarket AsterBarBuilderGroup AsterMdApi)
if(MSVC)
    target_compile_options(AsterMarketEngine PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterCtpAddress OBJECT asterctpaddress.h asterctpaddress.cpp)
target_link_libraries(AsterCtpAddress PUBLIC ws2_32)
if(MSVC)
    target_compile_options(AsterCtpAddress PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterMdApi OBJECT astermdapi.h astermdapi.cpp)
target_link_libraries(AsterMdApi PUBLIC CTP::thostmduserapi_se PRIVATE AsterApplication AsterCtpAddress AsterMulticastInstrument)
if(MSVC)
    target_compile_options(AsterMdApi PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterTdApi OBJECT astertdapi.h astertdapi.cpp)
target_link_libraries(AsterTdApi PUBLIC CTP::thosttraderapi_se PRIVATE
    AsterApplication AsterCtpAddress AsterMarket AsterOrderRequest AsterOrderAction AsterInstrument
    AsterExchange AsterProduct AsterAccount AsterInvestor AsterOrder AsterTrade AsterPosition
    AsterPositionDetail AsterMarginRate AsterCommissionRate AsterDate AsterTime AsterDateTime AsterTimeZone AsterError)
if(MSVC)
    target_compile_options(AsterTdApi PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

add_library(AsterServerCore OBJECT asterserver.h asterserver.cpp)
target_link_libraries(AsterServerCore PRIVATE AsterMarketEngine)
if(MSVC)
    target_compile_options(AsterServerCore PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")
    message(STATUS "AsterServer: add src/main.cpp and reconfigure to enable the executable.")
    return()
endif()

add_executable(AsterServer main.cpp)

target_include_directories(AsterServer PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")


target_link_libraries(AsterServer PRIVATE
    AsterMarginRate AsterCommissionRate AsterOrderRequest AsterOrderAction AsterInvestor AsterTradingBook AsterBarBuilder AsterBarBuilderGroup
    AsterServerCore AsterApplication AsterCtpAddress AsterMulticastInstrument AsterMdApi AsterTdApi AsterMarketEngine AsterError AsterAccount AsterPositionDetail AsterPosition AsterTrade AsterOrder AsterBar AsterInterval AsterTick AsterPriceLevel AsterMarket AsterInstrument AsterProduct AsterExchange AsterDate AsterTime AsterTimeRange AsterTradingHours AsterTradingDay AsterTradingCalendar AsterTimeZone AsterDateTime AsterDependency::drogon CTP::thostmduserapi_se CTP::thosttraderapi_se)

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
