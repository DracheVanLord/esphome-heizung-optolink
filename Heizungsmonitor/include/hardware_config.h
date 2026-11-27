#pragma once

constexpr int optolinkRxPin = 16;
constexpr int optolinkTxPin = 17;
constexpr int temperaturePin1 = 4;
constexpr int temperaturePin2 = 27;
constexpr const char* temperatureName1 = "Warmwasser Zirkulationsrücklauf";
constexpr const char* temperatureName2 = "Heizung Rücklauf";
constexpr int sdClockPin = 18;
constexpr int sdMisoPin = 19;
constexpr int sdMosiPin = 23;
constexpr int sdCsPin = 13;

// Expected components for the completed board. Missing components appear in the start test.
constexpr bool expectProbe1 = true;
constexpr bool expectProbe2 = true;
constexpr bool expectOptolink = true;
constexpr bool expectGovee = true;
constexpr bool expectSdCard = true;
