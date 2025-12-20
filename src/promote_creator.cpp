#include <string>
#include <map>
#include <sstream>
#include <regex>
#include <iostream>

void generateInitCode(const std::map<std::string, std::string>& m, const std::string& mapName)
{
    std::cout << "std::map<std::string, std::string> " << mapName << " = {\n";
    for (const auto& [key, val] : m)
    {
        std::cout << "    {\"" << key << "\", \"" << val << "\"},\n";
    }
    std::cout << "};\n";
}

std::map<std::string, std::string> parsePromotions(const std::string& input) {
    std::map<std::string, std::string> promotionMap;
    
    // Regex to match: code: "XXX", ... promotion: "YYY"
    std::regex pattern(R"(code:\s*"([^"]+)\"[^}]*promotion:\s*"([^"]+)\")");
    
    std::sregex_iterator it(input.begin(), input.end(), pattern);
    std::sregex_iterator end;
    
    while (it != end) {
        std::smatch match = *it;
        std::string code = match[1].str();
        std::string promotion = match[2].str();
        
        promotionMap[code] = promotion;
        
        ++it;
    }
    
    return promotionMap;
}

// Usage example:
int main() {
    std::string input = R"([{
        code: "K",
        name: "King",
        kanji: "王将",
        movement: "Q2",
        promotion: "-"
    }, {
        code: "CP",
        name: "Crown prince",
        kanji: "太子",
        movement: "K",
        promotion: "K"
    }, {
        code: "GG",
        name: "Great general",
        kanji: "大将",
        movement: "((cQcdQ)-Q)\",
        promotion: "-"
    }, {
        code: "GLG",
        name: "Gold general",
        kanji: "金将",
        movement: "WfF",
        promotion: "FCH"
    }, {
        code: "FCH",
        name: "Flying chariot",
        kanji: "飛車",
        movement: "R",
        promotion: "DK"
    }, {
        code: "RIG",
        name: "Right general",
        kanji: "右将",
        movement: "lFvWlW",
        promotion: "RA"
    }, {
        code: "RA",
        name: "Right army",
        kanji: "右軍",
        movement: "KrQ",
        promotion: "-"
    }, {
        code: "LG",
        name: "Left general",
        kanji: "左将",
        movement: "rFvWrW",
        promotion: "LA"
    }, {
        code: "LA",
        name: "Left army",
        kanji: "左軍",
        movement: "KlQ",
        promotion: "-"
    }, {
        code: "RS",
        name: "Rear standard",
        kanji: "後旗",
        movement: "B2R",
        promotion: "CST"
    }, {
        code: "CST",
        name: "Center standard",
        kanji: "中旗",
        movement: "B3R",
        promotion: "FST"
    }, {
        code: "FK",
        name: "Free king",
        kanji: "奔王",
        movement: "Q",
        promotion: "GG"
    }, {
        code: "FDE",
        name: "Free dream-eater",
        kanji: "奔獏",
        movement: "vQsR5",
        promotion: "FK"
    }, {
        code: "WDV",
        name: "Wooden dove",
        kanji: "鳩槃",
        movement: "R2BG(G-B2)\",
        promotion: "-"
    }, {
        code: "CDV",
        name: "Ceramic dove",
        kanji: "鳩盤",
        movement: "R2B",
        promotion: "-"
    }, {
        code: "ED",
        name: "Earth dragon",
        kanji: "地龍",
        movement: "fFbWfR2bB",
        promotion: "RDM"
    }, {
        code: "RDM",
        name: "Rain dragon",
        kanji: "雨龍",
        movement: "WbsRFbB",
        promotion: "GDR"
    }, {
        code: "FDM",
        name: "Free demon",
        kanji: "奔鬼",
        movement: "BvR5sR",
        promotion: "FK"
    }, {
        code: "RH",
        name: "Running horse",
        kanji: "走馬",
        movement: "bWbAfQ",
        promotion: "FDM"
    }, {
        code: "BC",
        name: "Beast cadet",
        kanji: "獣曹",
        movement: "B2fsR2",
        promotion: "BO"
    }, {
        code: "BO",
        name: "Beast officer",
        kanji: "獣吏",
        movement: "B3sR2fR3",
        promotion: "BB"
    }, {
        code: "T",
        name: "Tengu",
        kanji: "天狗",
        movement: "B(B-sB)\",
        promotion: "-"
    }, {
        code: "RME",
        name: "Right mountain eagle",
        kanji: "右山鷲",
        movement: "RrAblB2fBbrB",
        promotion: "FLE"
    }, {
        code: "FLE",
        name: "Flying eagle",
        kanji: "飛鷲",
        movement: "QfA",
        promotion: "GE"
    }, {
        code: "LME",
        name: "Left mountain eagle",
        kanji: "左山鷲",
        movement: "RlAfBblBbrB2",
        promotion: "FLE"
    }, {
        code: "FD",
        name: "Fire demon",
        kanji: "火鬼",
        movement: "vR2sQ",
        promotion: "FF"
    }, {
        code: "FF",
        name: "Free fire",
        kanji: "奔火",
        movement: "sQvR5",
        promotion: "-"
    }, {
        code: "W",
        name: "Whale",
        kanji: "鯨鯢",
        movement: "vRbB",
        promotion: "GWH"
    }, {
        code: "GWH",
        name: "Great whale",
        kanji: "大鯨",
        movement: "BvR",
        promotion: "-"
    }, {
        code: "RR",
        name: "Running rabbit",
        kanji: "走兎",
        movement: "bKfQ",
        promotion: "TF"
    }, {
        code: "TF",
        name: "Treacherous fox",
        kanji: "隠狐",
        movement: "BAGvRvDvH(AG-B)(vDvH-R)\",
        promotion: "MC"
    }, {
        code: "WT",
        name: "White tiger",
        kanji: "白虎",
        movement: "vR2sRflB",
        promotion: "DTG"
    }, {
        code: "DTG",
        name: "Divine tiger",
        kanji: "神虎",
        movement: "bR2fsRflB",
        promotion: "-"
    }, {
        code: "TS",
        name: "Turtle-snake",
        kanji: "玄武",
        movement: "KfrBblB",
        promotion: "DT"
    }, {
        code: "DT",
        name: "Divine turtle",
        kanji: "神亀",
        movement: "KfrBbB",
        promotion: "-"
    }, {
        code: "IC",
        name: "Incense chariot",
        kanji: "香車",
        movement: "fR",
        promotion: "WF"
    }, {
        code: "WF",
        name: "White foal",
        kanji: "白駒",
        movement: "vRfB",
        promotion: "GF"
    }, {
        code: "RVC",
        name: "Reverse chariot",
        kanji: "反車",
        movement: "vR",
        promotion: "W"
    }, {
        code: "FEL",
        name: "Fragrant elephant",
        kanji: "香象",
        movement: "Q2",
        promotion: "EK"
    }, {
        code: "EK",
        name: "Elephant king",
        kanji: "象王",
        movement: "R2B",
        promotion: "-"
    }, {
        code: "WE",
        name: "White elephant",
        kanji: "白象",
        movement: "Q2",
        promotion: "EK"
    }, {
        code: "TD",
        name: "Turtle dove",
        kanji: "山鳩",
        movement: "fB5bsW",
        promotion: "GD"
    }, {
        code: "GD",
        name: "Great dove",
        kanji: "大鳩",
        movement: "R3B",
        promotion: "WDV"
    }, {
        code: "FSW",
        name: "Flying swallow",
        kanji: "飛燕",
        movement: "bWfB",
        promotion: "FCH"
    }, {
        code: "FWO",
        name: "Fowl officer",
        kanji: "禽吏",
        movement: "B3fsR2",
        promotion: "F"
    }, {
        code: "F",
        name: "Fowl",
        kanji: "禽鳥",
        movement: "BbR2sR3fR",
        promotion: "-"
    }, {
        code: "GDR",
        name: "Great dragon",
        kanji: "大龍",
        movement: "BvR3",
        promotion: "AD"
    }, {
        code: "FOD",
        name: "Forest demon",
        kanji: "森鬼",
        movement: "fsR3fBbR",
        promotion: "TR"
    }, {
        code: "TR",
        name: "Thunder runner",
        kanji: "雷走",
        movement: "bsR4fQ",
        promotion: "-"
    }, {
        code: "MS",
        name: "Mountain stag",
        kanji: "山鹿",
        movement: "fB3fWsR2bR4",
        promotion: "GS"
    }, {
        code: "GS",
        name: "Great stag",
        kanji: "大鹿",
        movement: "RfAbB2",
        promotion: "FSG"
    }, {
        code: "RP",
        name: "Running pup",
        kanji: "走狗",
        movement: "WvR",
        promotion: "FL"
    }, {
        code: "FL",
        name: "Free leopard",
        kanji: "奔豹",
        movement: "BvR",
        promotion: "-"
    }, {
        code: "RSR",
        name: "Running serpent",
        kanji: "走蛇",
        movement: "WvR",
        promotion: "FSR"
    }, {
        code: "FSR",
        name: "Free serpent",
        kanji: "奔蛇",
        movement: "vRbB",
        promotion: "-"
    }, {
        code: "SSP",
        name: "Side serpent",
        kanji: "横蛇",
        movement: "bWfR3sR",
        promotion: "GSH"
    }, {
        code: "GSH",
        name: "Great shark",
        kanji: "大鱗",
        movement: "RbB2fB5",
        promotion: "-"
    }, {
        code: "RTG",
        name: "Running tiger",
        kanji: "走虎",
        movement: "vRsR2",
        promotion: "FT"
    }, {
        code: "FT",
        name: "Free tiger",
        kanji: "奔虎",
        movement: "BbsR",
        promotion: "-"
    }, {
        code: "RBE",
        name: "Running bear",
        kanji: "走熊",
        movement: "vRsR2",
        promotion: "FBE"
    }, {
        code: "FBE",
        name: "Free bear",
        kanji: "奔熊",
        movement: "BvR",
        promotion: "-"
    }, {
        code: "NS",
        name: "Nature spirit",
        kanji: "夜叉",
        movement: "fFbWsR3",
        promotion: "HT"
    }, {
        code: "HT",
        name: "Heavenly tetrarch",
        kanji: "四天",
        movement: "Q4",
        promotion: "-"
    }, {
        code: "BD",
        name: "Buddhist devil",
        kanji: "羅刹",
        movement: "fB3bsW",
        promotion: "HT"
    }, {
        code: "GOG",
        name: "Guardian of the gods",
        kanji: "金剛",
        movement: "R3",
        promotion: "HT"
    }, {
        code: "SWR",
        name: "Sumo wrestler",
        kanji: "力士",
        movement: "B3",
        promotion: "HT"
    }, {
        code: "SVG",
        name: "Silver general",
        kanji: "銀将",
        movement: "FfW",
        promotion: "VM"
    }, {
        code: "VM",
        name: "Vertical mover",
        kanji: "竪行",
        movement: "WvR",
        promotion: "FLO"
    }, {
        code: "DE",
        name: "Drunken elephant",
        kanji: "酔象",
        movement: "fsK",
        promotion: "CP"
    }, {
        code: "NK",
        name: "Neighboring king",
        kanji: "近王",
        movement: "fsK",
        promotion: "FST"
    }, {
        code: "FST",
        name: "Front standard",
        kanji: "前旗",
        movement: "B3R",
        promotion: "GST"
    }, {
        code: "GCH",
        name: "Gold chariot",
        kanji: "金車",
        movement: "FsR2vR",
        promotion: "PP"
    }, {
        code: "PP",
        name: "Playful parrot",
        kanji: "遊䳇",
        movement: "bB2fB3sR5vR",
        promotion: "-"
    }, {
        code: "SD",
        name: "Side dragon",
        kanji: "横龍",
        movement: "fsR",
        promotion: "RUD"
    }, {
        code: "RUD",
        name: "Running dragon",
        kanji: "走龍",
        movement: "fsQbR5",
        promotion: "-"
    }, {
        code: "RUS",
        name: "Running stag",
        kanji: "走鹿",
        movement: "bR2sRfB",
        promotion: "FSG"
    }, {
        code: "FSG",
        name: "Free stag",
        kanji: "奔鹿",
        movement: "Q",
        promotion: "-"
    }, {
        code: "RW",
        name: "Running wolf",
        kanji: "走狼",
        movement: "fWfBsR",
        promotion: "FW"
    }, {
        code: "FW",
        name: "Free wolf",
        kanji: "奔狼",
        movement: "fBfsR",
        promotion: "-"
    }, {
        code: "AG",
        name: "Angle general",
        kanji: "角将",
        movement: "((cBcdB)-B)\",
        promotion: "RAD"
    }, {
        code: "RAD",
        name: "Rain demon",
        kanji: "霖鬼",
        movement: "fR3sR2bB2bRfB(fA-B)\",
        promotion: "-"
    }, {
        code: "FLG",
        name: "Flying general",
        kanji: "飛将",
        movement: "((cRcdR)-R)\",
        promotion: "FCR"
    }, {
        code: "FCR",
        name: "Flying crocodile",
        kanji: "飛鰐",
        movement: "bB2fB3((cRcdR)-R)\",
        promotion: "-"
    }, {
        code: "RIT",
        name: "Right tiger",
        kanji: "右虎",
        movement: "FlQ",
        promotion: "WT"
    }, {
        code: "LTG",
        name: "Left tiger",
        kanji: "左虎",
        movement: "FrQ",
        promotion: "TS"
    }, {
        code: "RDR",
        name: "Right dragon",
        kanji: "右龍",
        movement: "rR2lQ",
        promotion: "BDR"
    }, {
        code: "BDR",
        name: "Blue dragon",
        kanji: "青龍",
        movement: "sR2vRfrB",
        promotion: "DD"
    }, {
        code: "LDR",
        name: "Left dragon",
        kanji: "左龍",
        movement: "lR2rQ",
        promotion: "VSP"
    }, {
        code: "VSP",
        name: "Vermillion sparrow",
        kanji: "朱雀",
        movement: "KflBbrB",
        promotion: "DSP"
    }, {
        code: "BB",
        name: "Beast bird",
        kanji: "獣鳥",
        movement: "BbR2sR3fR",
        promotion: "-"
    }, {
        code: "WID",
        name: "Wind dragon",
        kanji: "風龍",
        movement: "FfBbrBsR",
        promotion: "FRD"
    }, {
        code: "FRD",
        name: "Free dragon",
        kanji: "奔龍",
        movement: "BbsR",
        promotion: "-"
    }, {
        code: "FP",
        name: "Free pup",
        kanji: "奔狗",
        movement: "FsR2vRfB",
        promotion: "FDG"
    }, {
        code: "FDG",
        name: "Free dog",
        kanji: "奔犬",
        movement: "sR2bB2vRfB",
        promotion: "-"
    }, {
        code: "RBI",
        name: "Rushing bird",
        kanji: "行鳥",
        movement: "FsWfW2",
        promotion: "FDM"
    }, {
        code: "OK",
        name: "Old kite",
        kanji: "古鵄",
        movement: "B2sW",
        promotion: "T"
    }, {
        code: "PCK",
        name: "Peacock",
        kanji: "孔雀",
        movement: "bB2fB(fB-sB)\",
        promotion: "T"
    }, {
        code: "WD",
        name: "Water dragon",
        kanji: "水龍",
        movement: "RfB2bB4",
        promotion: "PHM"
    }, {
        code: "PHM",
        name: "Phoenix master",
        kanji: "鳳師",
        movement: "vQfGsR3",
        promotion: "-"
    }, {
        code: "FDR",
        name: "Fire dragon",
        kanji: "火龍",
        movement: "RbB2fB4",
        promotion: "KM"
    }, {
        code: "KM",
        name: "Kirin master",
        kanji: "麟師",
        movement: "vQvHsR3",
        promotion: "-"
    }, {
        code: "COG",
        name: "Copper general",
        kanji: "銅将",
        movement: "vWfF",
        promotion: "SM"
    }, {
        code: "SM",
        name: "Side mover",
        kanji: "横行",
        movement: "WsR",
        promotion: "FBO"
    }, {
        code: "SVC",
        name: "Silver chariot",
        kanji: "銀車",
        movement: "bFfB2vR",
        promotion: "GW"
    }, {
        code: "GW",
        name: "Goose wing",
        kanji: "鴻翼",
        movement: "FsW3vWW",
        promotion: "-"
    }, {
        code: "VB",
        name: "Vertical bear",
        kanji: "竪熊",
        movement: "bWsR2fR",
        promotion: "FBE"
    }, {
        code: "CH",
        name: "Cassia horse",
        kanji: "桂馬",
        movement: "ffN",
        promotion: "SS"
    }, {
        code: "SS",
        name: "Side soldier",
        kanji: "横兵",
        movement: "bWfR2sR",
        promotion: "WO"
    }, {
        code: "PIG",
        name: "Pig general",
        kanji: "豚将",
        movement: "bR2fB4",
        promotion: "FPI"
    }, {
        code: "FPI",
        name: "Free pig",
        kanji: "奔豚",
        movement: "FsR2vRfB",
        promotion: "-"
    }, {
        code: "CG",
        name: "Chicken general",
        kanji: "鶏将",
        movement: "bFfR4",
        promotion: "FRC"
    }, {
        code: "FRC",
        name: "Free chicken",
        kanji: "奔鶏",
        movement: "sR2bB2vRfB",
        promotion: "-"
    }, {
        code: "PG",
        name: "Pup general",
        kanji: "狗将",
        movement: "bFfR4",
        promotion: "FP"
    }, {
        code: "HG",
        name: "Horse general",
        kanji: "馬将",
        movement: "fFbWfR3",
        promotion: "FH"
    }, {
        code: "FH",
        name: "Free horse",
        kanji: "奔馬",
        movement: "FsR2vRfB",
        promotion: "-"
    }, {
        code: "OG",
        name: "Ox general",
        kanji: "牛将",
        movement: "fFbWfR3",
        promotion: "FRO"
    }, {
        code: "FRO",
        name: "Free ox",
        kanji: "奔牛",
        movement: "FsR2vRfB",
        promotion: "-"
    }, {
        code: "SBO",
        name: "Side boar",
        kanji: "横猪",
        movement: "KsR",
        promotion: "FBO"
    }, {
        code: "FBO",
        name: "Free boar",
        kanji: "奔猪",
        movement: "WfsRfB",
        promotion: "-"
    }, {
        code: "SR",
        name: "Silver rabbit",
        kanji: "銀兎",
        movement: "fB2bB",
        promotion: "W"
    }, {
        code: "GOS",
        name: "Gold stag",
        kanji: "金鹿",
        movement: "fBbB2",
        promotion: "WF"
    }, {
        code: "L",
        name: "Lion",
        kanji: "獅子",
        movement: "KDAN(cK-aK)\",
        promotion: "FFI"
    }, {
        code: "FFI",
        name: "Furious fiend",
        kanji: "奮迅",
        movement: "Q3DAN(cK-aK)\",
        promotion: "-"
    }, {
        code: "FWC",
        name: "Fowl cadet",
        kanji: "禽曹",
        movement: "B3fsR3",
        promotion: "FWO"
    }, {
        code: "FID",
        name: "Fierce dragon",
        kanji: "猛龍",
        movement: "W2((cBcdB)-B)\",
        promotion: "GDR"
    }, {
        code: "WDM",
        name: "Woodland demon",
        kanji: "林鬼",
        movement: "sR2bB2vRfB",
        promotion: "SP"
    }, {
        code: "SP",
        name: "Stone peng",
        kanji: "石鵬",
        movement: "BsR5",
        promotion: "-"
    }, {
        code: "VG",
        name: "Vice general",
        kanji: "副将",
        movement: "D((cBcdB)-B)\",
        promotion: "GG"
    }, {
        code: "SC",
        name: "Stone chariot",
        kanji: "石車",
        movement: "fFsR2vR",
        promotion: "WH"
    }, {
        code: "WH",
        name: "Walking heron",
        kanji: "歩䳲",
        movement: "sR2fB2vR",
        promotion: "-"
    }, {
        code: "CLE",
        name: "Cloud eagle",
        kanji: "雲鷲",
        movement: "sWfF3vWW",
        promotion: "SE"
    }, {
        code: "SE",
        name: "Strong eagle",
        kanji: "勁鷲",
        movement: "Q",
        promotion: "-"
    }, {
        code: "AM",
        name: "Angle mover",
        kanji: "角行",
        movement: "B",
        promotion: "DH"
    }, {
        code: "DH",
        name: "Dragon horse",
        kanji: "龍馬",
        movement: "WB",
        promotion: "HHW"
    }, {
        code: "DK",
        name: "Dragon king",
        kanji: "龍王",
        movement: "RF",
        promotion: "FLE"
    }, {
        code: "SW",
        name: "Side wolf",
        kanji: "横狼",
        movement: "flFbrFsR",
        promotion: "FW"
    }, {
        code: "FLC",
        name: "Flying cat",
        kanji: "飛猫",
        movement: "bWbFfsHfG",
        promotion: "FCH"
    }, {
        code: "MH",
        name: "Mountain hawk",
        kanji: "山鷹",
        movement: "fDbB2RfB",
        promotion: "HHW"
    }, {
        code: "HHW",
        name: "Horned hawk",
        kanji: "角鷹",
        movement: "QfD",
        promotion: "GH"
    }, {
        code: "VT",
        name: "Vertical tiger",
        kanji: "竪虎",
        movement: "fRbR2",
        promotion: "FT"
    }, {
        code: "S",
        name: "Soldier",
        kanji: "兵士",
        movement: "R",
        promotion: "CV"
    }, {
        code: "CV",
        name: "Cavalier",
        kanji: "騎士",
        movement: "RfB",
        promotion: "-"
    }, {
        code: "LS",
        name: "Little standard",
        kanji: "小旗",
        movement: "RfB2bF",
        promotion: "RS"
    }, {
        code: "CLD",
        name: "Cloud dragon",
        kanji: "雲龍",
        movement: "BWbR",
        promotion: "GDR"
    }, {
        code: "CPC",
        name: "Copper chariot",
        kanji: "銅車",
        movement: "fB3vR",
        promotion: "CE"
    }, {
        code: "CE",
        name: "Copper elephant",
        kanji: "銅象",
        movement: "KvR",
        promotion: "-"
    }, {
        code: "RC",
        name: "Running chariot",
        kanji: "走車",
        movement: "R",
        promotion: "CAC"
    }, {
        code: "CAC",
        name: "Cannon chariot",
        kanji: "炮車",
        movement: "WfBvR",
        promotion: "-"
    }, {
        code: "RHS",
        name: "Ram's-head soldier",
        kanji: "羊兵",
        movement: "bWfB",
        promotion: "TGS"
    }, {
        code: "TGS",
        name: "Tiger soldier",
        kanji: "虎兵",
        movement: "bWfR2fB",
        promotion: "-"
    }, {
        code: "FIO",
        name: "Fierce ox",
        kanji: "猛牛",
        movement: "vWfB",
        promotion: "FLO"
    }, {
        code: "FLO",
        name: "Flying ox",
        kanji: "飛牛",
        movement: "BvR",
        promotion: "FO"
    }, {
        code: "AD",
        name: "Ancient dragon",
        kanji: "元龍",
        movement: "B{F,B}>",
        promotion: "-"
    }, {
        code: "GBI",
        name: "Gold bird",
        kanji: "金翅",
        movement: "bF3sbW3vR{FL,FR}>",
        promotion: "FBI"
    }, {
        code: "FBI",
        name: "Free bird",
        kanji: "奔翅",
        movement: "RbB3{FL,FR}>",
        promotion: "-"
    }, {
        code: "DS",
        name: "Dark spirit",
        kanji: "無明",
        movement: "WfrFbF",
        promotion: "BS"
    }, {
        code: "BS",
        name: "Buddhist spirit",
        kanji: "法性",
        movement: "QDAN(cK-aK)\",
        promotion: "-"
    }, {
        code: "DV",
        name: "Deva",
        kanji: "提婆",
        movement: "WflFbF",
        promotion: "KT"
    }, {
        code: "KT",
        name: "King of teachings",
        kanji: "教王",
        movement: "{F,FR,R,BR,B,BL,L,FL}>",
        promotion: "-"
    }, {
        code: "WC",
        name: "Wood chariot",
        kanji: "木車",
        movement: "flFbrFvR",
        promotion: "WST"
    }, {
        code: "WST",
        name: "Wind snapping turtle",
        kanji: "風鼈",
        movement: "fB2vR",
        promotion: "-"
    }, {
        code: "GF",
        name: "Great foal",
        kanji: "大駒",
        movement: "sR2vRfB",
        promotion: "-"
    }, {
        code: "LHD",
        name: "Howling dog (left)\",
        kanji: "𠵇犬",
        movement: "bWfR",
        promotion: "LED"
    }, {
        code: "LED",
        name: "Left dog",
        kanji: "左犬",
        movement: "bWfRbrB",
        promotion: "-"
    }, {
        code: "RHD",
        name: "Howling dog (right)\",
        kanji: "𠵇犬",
        movement: "bWfR",
        promotion: "RID"
    }, {
        code: "RID",
        name: "Right dog",
        kanji: "右犬",
        movement: "bWfRblB",
        promotion: "-"
    }, {
        code: "PS",
        name: "Prancing stag",
        kanji: "踊鹿",
        movement: "vWsW2fF",
        promotion: "SQM"
    }, {
        code: "SQM",
        name: "Square mover",
        kanji: "方行",
        movement: "R",
        promotion: "STC"
    }, {
        code: "WO",
        name: "Water ox",
        kanji: "水牛",
        movement: "vR2sQ",
        promotion: "GDE"
    }, {
        code: "GDE",
        name: "Great dream-eater",
        kanji: "大獏",
        movement: "QsH",
        promotion: "-"
    }, {
        code: "FIL",
        name: "Fierce leopard",
        kanji: "猛豹",
        movement: "vK",
        promotion: "AM"
    }, {
        code: "FIE",
        name: "Fierce eagle",
        kanji: "猛鷲",
        movement: "B2fsW",
        promotion: "FLE"
    }, {
        code: "FLD",
        name: "Flying dragon",
        kanji: "飛龍",
        movement: "A",
        promotion: "DK"
    }, {
        code: "PSR",
        name: "Poisonous serpent",
        kanji: "毒蛇",
        movement: "sfW2bW1fF",
        promotion: "HM"
    }, {
        code: "HM",
        name: "Hook mover",
        kanji: "鉤行",
        movement: "R(R-sR)\",
        promotion: "-"
    }, {
        code: "FGO",
        name: "Flying goose",
        kanji: "鳫飛",
        movement: "vWfF",
        promotion: "SWW"
    }, {
        code: "SWW",
        name: "Swallow's wings",
        kanji: "燕羽",
        movement: "WsR",
        promotion: "GSW"
    }, {
        code: "SCR",
        name: "Strutting crow",
        kanji: "烏行",
        movement: "fWbF",
        promotion: "FHW"
    }, {
        code: "FHW",
        name: "Flying hawk",
        kanji: "飛鷹",
        movement: "BfW",
        promotion: "-"
    }, {
        code: "BDG",
        name: "Blind dog",
        kanji: "盲犬",
        movement: "fFbsW",
        promotion: "FIS"
    }, {
        code: "FIS",
        name: "Fierce stag",
        kanji: "猛鹿",
        movement: "FfW",
        promotion: "RSB"
    }, {
        code: "WG",
        name: "Water general",
        kanji: "水将",
        movement: "fB3vW",
        promotion: "VG"
    }, {
        code: "FG",
        name: "Fire general",
        kanji: "火将",
        movement: "fFvR3",
        promotion: "GG"
    }, {
        code: "PH",
        name: "Phoenix",
        kanji: "鳳凰",
        movement: "WA",
        promotion: "GBI"
    }, {
        code: "KR",
        name: "Kirin",
        kanji: "麒麟",
        movement: "FvWsD",
        promotion: "GBI"
    }, {
        code: "LT",
        name: "Little turtle",
        kanji: "小亀",
        movement: "vQsR2vD",
        promotion: "TT"
    }, {
        code: "TT",
        name: "Treasure turtle",
        kanji: "宝亀",
        movement: "QD",
        promotion: "-"
    }, {
        code: "GT",
        name: "Great turtle",
        kanji: "大亀",
        movement: "vQvHsR3",
        promotion: "ST"
    }, {
        code: "ST",
        name: "Spirit turtle",
        kanji: "霊亀",
        movement: "QH",
        promotion: "-"
    }, {
        code: "C",
        name: "Capricorn",
        kanji: "摩羯",
        movement: "B(B-sB)\",
        promotion: "HM"
    }, {
        code: "TC",
        name: "Tile chariot",
        kanji: "瓦車",
        movement: "frFblFvR",
        promotion: "RT"
    }, {
        code: "RT",
        name: "Running tile",
        kanji: "走瓦",
        movement: "vRsR2",
        promotion: "-"
    }, {
        code: "VW",
        name: "Vertical wolf",
        kanji: "竪狼",
        movement: "sWbR3fR",
        promotion: "RW"
    }, {
        code: "SO",
        name: "Side ox",
        kanji: "横牛",
        movement: "frFblFsR",
        promotion: "FLO"
    }, {
        code: "DO",
        name: "Donkey",
        kanji: "驢馬",
        movement: "R2",
        promotion: "CDV"
    }, {
        code: "FLH",
        name: "Flying horse",
        kanji: "馬麟",
        movement: "B2",
        promotion: "FK"
    }, {
        code: "FB",
        name: "Fierce bear",
        kanji: "猛熊",
        movement: "fB2fsW",
        promotion: "GBE"
    }, {
        code: "GBE",
        name: "Great bear",
        kanji: "大熊",
        movement: "WfQ",
        promotion: "-"
    }, {
        code: "AB",
        name: "Angry boar",
        kanji: "嗔猪",
        movement: "sK",
        promotion: "FBO"
    }, {
        code: "EW",
        name: "Evil wolf",
        kanji: "悪狼",
        movement: "fFfsW",
        promotion: "PW"
    }, {
        code: "PW",
        name: "Poisonous wolf",
        kanji: "毒狼",
        movement: "K",
        promotion: "-"
    }, {
        code: "WIH",
        name: "Wind horse",
        kanji: "風馬",
        movement: "fFbR2fR",
        promotion: "HH"
    }, {
        code: "HH",
        name: "Heavenly horse",
        kanji: "天馬",
        movement: "vNfR",
        promotion: "-"
    }, {
        code: "FC",
        name: "Flying chicken",
        kanji: "鶏飛",
        movement: "sWfF",
        promotion: "RHW"
    }, {
        code: "RHW",
        name: "Raiding hawk",
        kanji: "延鷹",
        movement: "fFsWfR",
        promotion: "-"
    }, {
        code: "OM",
        name: "Old monkey",
        kanji: "古猿",
        movement: "FbW",
        promotion: "MW"
    }, {
        code: "MW",
        name: "Mountain witch",
        kanji: "山母",
        movement: "BbR",
        promotion: "-"
    }, {
        code: "HC",
        name: "Huai chicken",
        kanji: "淮鶏",
        movement: "fFbsW",
        promotion: "WS"
    }, {
        code: "WS",
        name: "Wizard stork",
        kanji: "仙⿱而鷦",
        movement: "fBsbR",
        promotion: "-"
    }, {
        code: "NB",
        name: "Northern barbarian",
        kanji: "北狄",
        movement: "vWsW2fF",
        promotion: "WDV"
    }, {
        code: "SB",
        name: "Southern barbarian",
        kanji: "南蛮",
        movement: "vWsW2fF",
        promotion: "GBI"
    }, {
        code: "WB",
        name: "Western barbarian",
        kanji: "西戎",
        movement: "sWvW2fF",
        promotion: "LD"
    }, {
        code: "LD",
        name: "Lion dog",
        kanji: "狛犬",
        movement: "QHG",
        promotion: "GEL"
    }, {
        code: "EB",
        name: "Eastern barbarian",
        kanji: "東夷",
        movement: "sWvW2fF",
        promotion: "L"
    }, {
        code: "RSB",
        name: "Rushing boar",
        kanji: "行猪",
        movement: "fsK",
        promotion: "-"
    }, {
        code: "FIW",
        name: "Fierce wolf",
        kanji: "猛狼",
        movement: "WfF",
        promotion: "BE"
    }, {
        code: "BE",
        name: "Bear's eyes",
        kanji: "熊眼",
        movement: "K",
        promotion: "-"
    }, {
        code: "MC",
        name: "Mountain crane",
        kanji: "山鶻",
        movement: "QDAHG(4,0)(4,4)(D-R)(A-B)(H-R)(G-B)((4,0)-R)((4,4)-B)\",
        promotion: "-"
    }, {
        code: "CM",
        name: "Center master",
        kanji: "中師",
        movement: "sR3bB3vDfAvRfB",
        promotion: "-"
    }, {
        code: "PM",
        name: "Peng master",
        kanji: "鵬師",
        movement: "fGbB5fBsR5vR",
        promotion: "-"
    }, {
        code: "EC",
        name: "Earth chariot",
        kanji: "土車",
        movement: "WvR",
        promotion: "RB"
    }, {
        code: "RB",
        name: "Reed bird",
        kanji: "芦鳥",
        movement: "sR2bB2vR",
        promotion: "-"
    }, {
        code: "DSP",
        name: "Divine sparrow",
        kanji: "神雀",
        movement: "WfrFflBbB",
        promotion: "-"
    }, {
        code: "DD",
        name: "Divine dragon",
        kanji: "神龍",
        movement: "lR2vrRfrB",
        promotion: "-"
    }, {
        code: "EBG",
        name: "Enchanted badger",
        kanji: "変狸",
        movement: "R2",
        promotion: "CDV"
    }, {
        code: "H",
        name: "Horseman",
        kanji: "騎兵",
        movement: "sR2vRfB",
        promotion: "CV"
    }, {
        code: "SWO",
        name: "Swooping owl",
        kanji: "鴟行",
        movement: "fWbF",
        promotion: "CLE"
    }, {
        code: "CMK",
        name: "Climbing monkey",
        kanji: "登猿",
        movement: "vWfF",
        promotion: "FIS"
    }, {
        code: "CSW",
        name: "Cat sword",
        kanji: "猫刀",
        movement: "F",
        promotion: "DH"
    }, {
        code: "GSW",
        name: "Gliding swallow",
        kanji: "燕行",
        movement: "R",
        promotion: "-"
    }, {
        code: "BM",
        name: "Blind monkey",
        kanji: "盲猿",
        movement: "sK",
        promotion: "FLS"
    }, {
        code: "FLS",
        name: "Flying stag",
        kanji: "飛鹿",
        movement: "KvR",
        promotion: "-"
    }, {
        code: "BT",
        name: "Blind tiger",
        kanji: "盲虎",
        movement: "FbWsW",
        promotion: "FLS"
    }, {
        code: "OC",
        name: "Ox chariot",
        kanji: "牛車",
        movement: "fR",
        promotion: "PO"
    }, {
        code: "PO",
        name: "Plodding ox",
        kanji: "歬牛",
        movement: "FvR",
        promotion: "-"
    }, {
        code: "SF",
        name: "Side flyer",
        kanji: "横飛",
        movement: "FsR",
        promotion: "SD"
    }, {
        code: "BBE",
        name: "Blind bear",
        kanji: "盲熊",
        movement: "sK",
        promotion: "FLS"
    }, {
        code: "OR",
        name: "Old rat",
        kanji: "老鼠",
        movement: "fWbF",
        promotion: "MB"
    }, {
        code: "MB",
        name: "Mocking bird",
        kanji: "⿰古寺⿱時鳥",
        movement: "vRfB",
        promotion: "-"
    }, {
        code: "STC",
        name: "Strong chariot",
        kanji: "強車",
        movement: "RfB",
        promotion: "-"
    }, {
        code: "CS",
        name: "Coiled serpent",
        kanji: "蟠蛇",
        movement: "vWbF",
        promotion: "CD"
    }, {
        code: "CD",
        name: "Coiled dragon",
        kanji: "蟠龍",
        movement: "vRbB",
        promotion: "-"
    }, {
        code: "RD",
        name: "Reclining dragon",
        kanji: "臥龍",
        movement: "W",
        promotion: "GDR"
    }, {
        code: "FE",
        name: "Free eagle",
        kanji: "奔鷲",
        movement: "QDAHGf(4,4)(cK-bK)(D-R)(A-B)(H-R)(G-B)(f(4,4)-B)\",
        promotion: "-"
    }, {
        code: "LH",
        name: "Lion hawk",
        kanji: "獅鷹",
        movement: "WBDAN(cK-aK)\",
        promotion: "-"
    }, {
        code: "CHS",
        name: "Chariot soldier",
        kanji: "車兵",
        movement: "sR2vQ",
        promotion: "HTK"
    }, {
        code: "HTK",
        name: "Heavenly tetrarch king",
        kanji: "四天王",
        movement: "QDA(D-R)(A-B)\",
        promotion: "-"
    }, {
        code: "VS",
        name: "Vertical soldier",
        kanji: "竪兵",
        movement: "bWsR2fR",
        promotion: "CHS"
    }, {
        code: "WIG",
        name: "Wind general",
        kanji: "風将",
        movement: "fFbWfR3",
        promotion: "FWI"
    }, {
        code: "FWI",
        name: "Fierce wind",
        kanji: "暴風",
        movement: "vQW",
        promotion: "-"
    }, {
        code: "RG",
        name: "River general",
        kanji: "川将",
        movement: "fFbWfR3",
        promotion: "HR"
    }, {
        code: "HR",
        name: "Huai river",
        kanji: "淮川",
        movement: "WsQ",
        promotion: "-"
    }, {
        code: "MG",
        name: "Mountain general",
        kanji: "山将",
        movement: "fB3vW",
        promotion: "MT"
    }, {
        code: "MT",
        name: "Mount Tai",
        kanji: "泰山",
        movement: "BfsR5",
        promotion: "-"
    }, {
        code: "GST",
        name: "Great standard",
        kanji: "大旗",
        movement: "RbB3fB",
        promotion: "-"
    }, {
        code: "HS",
        name: "Horse soldier",
        kanji: "馬兵",
        movement: "bWsR3fQ",
        promotion: "RH"
    }, {
        code: "WOG",
        name: "Wood general",
        kanji: "木将",
        movement: "fB2",
        promotion: "WE"
    }, {
        code: "OS",
        name: "Ox soldier",
        kanji: "牛兵",
        movement: "bWsR3fQ",
        promotion: "RO"
    }, {
        code: "RO",
        name: "Running ox",
        kanji: "走牛",
        movement: "bR2fsRfB",
        promotion: "-"
    }, {
        code: "EG",
        name: "Earth general",
        kanji: "土将",
        movement: "vW",
        promotion: "WE"
    }, {
        code: "BOS",
        name: "Boar soldier",
        kanji: "猪兵",
        movement: "bWsR2fQ",
        promotion: "RBO"
    }, {
        code: "RBO",
        name: "Running boar",
        kanji: "走猪",
        movement: "WvR",
        promotion: "-"
    }, {
        code: "SG",
        name: "Stone general",
        kanji: "石将",
        movement: "fF",
        promotion: "WE"
    }, {
        code: "LPS",
        name: "Leopard soldier",
        kanji: "豹兵",
        movement: "bWsR2fQ",
        promotion: "RL"
    }, {
        code: "RL",
        name: "Running leopard",
        kanji: "走豹",
        movement: "fBfsR",
        promotion: "-"
    }, {
        code: "TG",
        name: "Tile general",
        kanji: "瓦将",
        movement: "bWfF",
        promotion: "WE"
    }, {
        code: "BES",
        name: "Bear soldier",
        kanji: "熊兵",
        movement: "bWsR2fQ",
        promotion: "STB"
    }, {
        code: "STB",
        name: "Strong bear",
        kanji: "強熊",
        movement: "bR2fsQ",
        promotion: "-"
    }, {
        code: "IG",
        name: "Iron general",
        kanji: "鉄将",
        movement: "fWfF",
        promotion: "WE"
    }, {
        code: "GM",
        name: "Great master",
        kanji: "大師",
        movement: "fGfHbB5sR5fBvR",
        promotion: "-"
    }, {
        code: "RCH",
        name: "Right chariot",
        kanji: "右車",
        movement: "rWfRflBbrB",
        promotion: "RIC"
    }, {
        code: "RIC",
        name: "Right iron chariot",
        kanji: "右鉄車",
        movement: "rWbBflB",
        promotion: "-"
    }, {
        code: "LC",
        name: "Left chariot",
        kanji: "左車",
        movement: "lWfRfrBblB",
        promotion: "LIC"
    }, {
        code: "LIC",
        name: "Left iron chariot",
        kanji: "左鉄車",
        movement: "lWbBfrB",
        promotion: "-"
    }, {
        code: "SMK",
        name: "Side monkey",
        kanji: "横猿",
        movement: "bWfFsR",
        promotion: "SS"
    }, {
        code: "FO",
        name: "Fire ox",
        kanji: "火牛",
        movement: "vQW",
        promotion: "-"
    }, {
        code: "LBS",
        name: "Longbow soldier",
        kanji: "弩兵",
        movement: "bWsR2fRfB5",
        promotion: "LBG"
    }, {
        code: "LBG",
        name: "Longbow general",
        kanji: "弩将",
        movement: "fBvRsR5",
        promotion: "-"
    }, {
        code: "VP",
        name: "Vertical pup",
        kanji: "竪狗",
        movement: "bFbWfR",
        promotion: "LK"
    }, {
        code: "LK",
        name: "Leopard king",
        kanji: "豹王",
        movement: "Q5",
        promotion: "-"
    }, {
        code: "VH",
        name: "Vertical horse",
        kanji: "竪馬",
        movement: "fFbWfR",
        promotion: "DH"
    }, {
        code: "CAS",
        name: "Cannon soldier",
        kanji: "炮兵",
        movement: "fB5bWsR3fR7",
        promotion: "CAG"
    }, {
        code: "CAG",
        name: "Cannon general",
        kanji: "炮将",
        movement: "bR2sR3fQ",
        promotion: "-"
    }, {
        code: "SWS",
        name: "Sword soldier",
        kanji: "刀兵",
        movement: "bWfF",
        promotion: "SWG"
    }, {
        code: "SWG",
        name: "Sword general",
        kanji: "刀将",
        movement: "bWfQ3",
        promotion: "-"
    }, {
        code: "GH",
        name: "Great hawk",
        kanji: "大鷹",
        movement: "QfD(fD-R)\",
        promotion: "-"
    }, {
        code: "GE",
        name: "Great eagle",
        kanji: "大鷲",
        movement: "QfA(fA-B)\",
        promotion: "-"
    }, {
        code: "SPS",
        name: "Spear soldier",
        kanji: "鎗兵",
        movement: "WfR",
        promotion: "SPG"
    }, {
        code: "SPG",
        name: "Spear general",
        kanji: "鎗将",
        movement: "bR2sR3fR",
        promotion: "-"
    }, {
        code: "VL",
        name: "Vertical leopard",
        kanji: "竪豹",
        movement: "WfFfR",
        promotion: "GL"
    }, {
        code: "GL",
        name: "Great leopard",
        kanji: "大豹",
        movement: "bWsR2fRfB3",
        promotion: "-"
    }, {
        code: "FIT",
        name: "Fierce tiger",
        kanji: "猛虎",
        movement: "fR",
        promotion: "GTG"
    }, {
        code: "GTG",
        name: "Great tiger",
        kanji: "大虎",
        movement: "WbsR",
        promotion: "-"
    }, {
        code: "CBS",
        name: "Crossbow soldier",
        kanji: "弓兵",
        movement: "fB3bWsR3fR5",
        promotion: "CBG"
    }, {
        code: "CBG",
        name: "Crossbow general",
        kanji: "弓将",
        movement: "bR2sR3fRfB5",
        promotion: "-"
    }, {
        code: "RDG",
        name: "Roaring dog",
        kanji: "吼犬",
        movement: "HfGRbB3fB",
        promotion: "LD"
    }, {
        code: "GEL",
        name: "Great elephant",
        kanji: "大象",
        movement: "fB3{F,R,BR,B,BL,L}>",
        promotion: "-"
    }, {
        code: "D",
        name: "Dog",
        kanji: "犬",
        movement: "fWfF",
        promotion: "MUG"
    }, {
        code: "MUG",
        name: "Multi general",
        kanji: "雜将",
        movement: "vRfB",
        promotion: "-"
    }, {
        code: "GB",
        name: "Go-between",
        kanji: "仲人",
        movement: "vW",
        promotion: "DE"
    }, {
        code: "P",
        name: "Pawn",
        kanji: "歩兵",
        movement: "fW",
        promotion: "GLG"
    }])";
    
    std::map<std::string, std::string> promotions = parsePromotions(input);
    
    // promotions will contain:
    // {"CP" -> "K", "GLG" -> "FCH", ...}
    
    for (const auto& [piece, promo] : promotions) {
        std::cout << piece << " -> " << promo << std::endl;
    }



    generateInitCode(promotions, "myMapCopy");
    
    return 0;
}