#pragma once
#include <cstdint>
#include <cstring>

// Positive list for validation/preview only. This is NOT a hardware write list.
// Addresses: openv/vcontrold xml/300/vito.xml; ranges: KW2 DP lists.
struct ControlSpec {
    const char* key;
    const char* name;
    const char* unit;
    uint16_t address;
    int minimumTenths, maximumTenths, stepTenths;
    bool expert = false;
};
constexpr ControlSpec controlSpecs[] = {
    {"program_a1","Betriebsprogramm · A1","Rohwert",0x2301,0,50,10},
    {"program_m2","Betriebsprogramm · M2","Rohwert",0x3301,0,50,10},
    {"eco_a1","Sparbetrieb · A1","Status",0x2302,0,10,10},
    {"eco_m2","Sparbetrieb · M2","Status",0x3302,0,10,10},
    {"party_a1","Partybetrieb · A1","Status",0x2303,0,10,10},
    {"party_m2","Partybetrieb · M2","Status",0x3303,0,10,10},
    {"party_temp_a1","Party-Solltemperatur · A1","°C",0x2308,30,370,10},
    {"party_temp_m2","Party-Solltemperatur · M2","°C",0x3308,30,370,10},
    {"normal_a1","Raum-Soll normal · A1","°C",0x2306,30,370,10},
    {"reduced_a1","Raum-Soll reduziert · A1","°C",0x2307,30,370,10},
    {"normal_m2","Raum-Soll normal · M2","°C",0x3306,30,370,10},
    {"reduced_m2","Raum-Soll reduziert · M2","°C",0x3307,30,370,10},
    {"hot_water","Warmwasser-Soll","°C",0x6300,100,600,10},
    {"slope_m2","Heizkennlinienneigung · M2","",0x3305,2,35,1},
    {"level_m2","Heizkennlinienniveau · M2","K",0x3304,-130,400,10},
    // Candidate only: manual p.100, KW2 DP lists, one unsigned byte.
    {"circ_interval","73 · Zirkulationsintervalle","Rohwert",0x6773,0,70,10,true},
};
inline const ControlSpec* findControl(const char* key) {
    for(const auto& spec:controlSpecs)if(!strcmp(spec.key,key))return &spec;
    return nullptr;
}
inline bool validControlValue(const ControlSpec& spec,int tenths) {
    if(!strncmp(spec.key,"program_",8) && tenths!=0 && tenths!=30 && tenths!=40 && tenths!=50)return false;
    return tenths>=spec.minimumTenths && tenths<=spec.maximumTenths &&
           (tenths-spec.minimumTenths)%spec.stepTenths==0;
}
// No user request, preference or HTTP argument can activate hardware writes.
constexpr bool realControlWritesEnabled = false;
inline bool realControlWriteAllowed(uint16_t) { return false; }
