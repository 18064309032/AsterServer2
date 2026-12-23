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
add_aster_test(AsterMdApi AsterError AsterTick AsterPriceLevel AsterDateTime AsterTimeZone AsterTime AsterDate)
add_custom_command(TARGET AsterMdApiTest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:CTP::thostmduserapi_se> $<TARGET_FILE_DIR:AsterMdApiTest>
    VERBATIM)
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
