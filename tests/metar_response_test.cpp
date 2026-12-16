#include <iostream>
#include <string>

#include "metar.h"

int main() {
    int failures = 0;
    auto check = [&](const char* name, bool ok, bool expected) {
        if (ok != expected) {
            std::cerr << "FAIL: " << name << " (expected " << expected << ", got " << ok << ")\n";
            ++failures;
        }
    };

    wx::Report report;
    const std::string valid = "KBOS 161251Z 27012KT 10SM FEW045 08/02 A3001";
    check("accepts a current report for the requested station", wx::parseMetarResponse("KBOS", valid, report), true);
    check("parses the accepted station and observation time", report.icao == "KBOS" && report.hour == 12 && report.minute == 51, true);
    check("accepts a SPECI response for the requested station", wx::parseMetarResponse("KBOS", "SPECI KBOS 161251Z 27012KT 10SM CLR 08/02 A3001", report), true);
    check("rejects a response for another station", wx::parseMetarResponse("KBOS", "KJFK 161251Z 27012KT 10SM CLR 08/02 A3001", report), false);
    check("rejects a response without an observation time", wx::parseMetarResponse("KBOS", "KBOS 27012KT 10SM CLR 08/02 A3001", report), false);
    check("rejects an invalid observation hour", wx::parseMetarResponse("KBOS", "KBOS 163051Z 27012KT 10SM CLR 08/02 A3001", report), false);
    check("rejects malformed or non-METAR content", wx::parseMetarResponse("KBOS", "<html>service unavailable</html>", report), false);
    check("rejects a malformed requested station", wx::parseMetarResponse("BOS", valid, report), false);
    return failures ? 1 : 0;
}
