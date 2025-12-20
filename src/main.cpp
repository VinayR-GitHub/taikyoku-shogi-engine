#include "board.hpp"
#include "movegen.hpp"
#include "tsfen.hpp"

#include<iostream>
#include <string>
#include <vector>
#include <sstream>
#include <set>

#include "makemove.hpp"
#include "eval.hpp"
#include "search.hpp"

std::vector<std::string> splitBySpaces(const std::string& str) {
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string token;
    
    while (ss >> token) {
        result.push_back(token);
    }
    
    return result;
}

std::string initial = "IC,WT,RR,W,FD,RME,T,BC,RH,FDM,ED,WDV,FDE,FK,RS,RIG,GLG,CP,K,GLG,LG,RS,FK,FDE,CDV,ED,FDM,RH,BC,T,LME,FD,W,RR,TS,IC/RVC,FEL,TD,FSW,FWO,RDM,FOD,MS,RP,RSR,SSP,GD,RTG,RBE,NS,GOG,SVG,DE,NK,SVG,SWR,BD,RBE,RTG,GD,SSP,RSR,RP,MS,FOD,RDM,FWO,FSW,TD,WE,RVC/GCH,SD,RUS,RW,AG,FLG,RIT,RDR,BO,WID,FP,RBI,OK,PCK,WD,FDR,COG,PHM,KM,COG,FDR,WD,PCK,OK,RBI,FP,WID,BO,LDR,LTG,FLG,AG,RW,RUS,SD,GCH/SVC,VB,CH,PIG,CG,PG,HG,OG,CST,SBO,SR,GOS,L,FWC,GS,FID,WDM,VG,GG,WDM,FID,GS,FWC,L,GOS,SR,SBO,CST,OG,HG,PG,CG,PIG,CH,VB,SVC/SC,CLE,AM,FCH,SW,FLC,MH,VT,S,LS,CLD,CPC,RC,RHS,FIO,GDR,GBI,DS,DV,GBI,GDR,FIO,RHS,RC,CPC,CLD,LS,S,VT,MH,FLC,SW,FCH,AM,CLE,SC/WC,WF,RHD,SM,PS,WO,FIL,FIE,FLD,PSR,FGO,SCR,BDG,WG,FG,PH,HM,LT,GT,C,KR,FG,WG,BDG,SCR,FGO,PSR,FLD,FIE,FIL,WO,PS,SM,LHD,WF,WC/TC,VW,SO,DO,FLH,FB,AB,EW,WIH,FC,OM,HC,NB,SB,FIS,FIW,TF,CM,PM,TF,FIW,FIS,EB,WB,HC,OM,FC,WIH,EW,AB,FB,FLH,DO,SO,VW,TC/EC,VSP,EBG,H,SWO,CMK,CSW,SWW,BM,BT,OC,SF,BBE,OR,SQM,CS,RD,FE,LH,RD,CS,SQM,OR,BBE,SF,OC,BT,BM,SWW,CSW,CMK,SWO,H,EBG,BDR,EC/CHS,SS,VS,WIG,RG,MG,FST,HS,WOG,OS,EG,BOS,SG,LPS,TG,BES,IG,GST,GM,IG,BES,TG,LPS,SG,BOS,EG,OS,WOG,HS,FST,MG,RG,WIG,VS,SS,CHS/RCH,SMK,VM,FLO,LBS,VP,VH,CAS,DH,DK,SWS,HHW,FLE,SPS,VL,FIT,CBS,RDG,LD,CBS,FIT,VL,SPS,FLE,HHW,SWS,DK,DH,CAS,VH,VP,LBS,FLO,VM,SMK,LC/P36/5,D,4,GB,3,D,6,D,3,GB,4,D,5/36/36/36/36/36/36/36/36/36/36/36/36/5,d,4,gb,3,d,6,d,3,gb,4,d,5/p36/lc,smk,vm,flo,lbs,vp,vh,cas,dh,dk,sws,hhw,fle,sps,vl,fit,cbs,ld,rdg,cbs,fit,vl,sps,fle,hhw,sws,dk,dh,cas,vh,vp,lbs,flo,vm,smk,rch/chs,ss,vs,wig,rg,mg,fst,hs,wog,os,eg,bos,sg,lps,tg,bes,ig,gm,gst,ig,bes,tg,lps,sg,bos,eg,os,wog,hs,fst,mg,rg,wig,vs,ss,chs/ec,bdr,ebg,h,swo,cmk,csw,sww,bm,bt,oc,sf,bbe,or,sqm,cs,rd,lh,fe,rd,cs,sqm,or,bbe,sf,oc,bt,bm,sww,csw,cmk,swo,h,ebg,vsp,ec/tc,vw,so,do,flh,fb,ab,ew,wih,fc,om,hc,wb,eb,fis,fiw,tf,pm,cm,tf,fiw,fis,sb,nb,hc,om,fc,wih,ew,ab,fb,flh,do,so,vw,tc/wc,wf,lhd,sm,ps,wo,fil,fie,fld,psr,fgo,scr,bdg,wg,fg,kr,c,gt,lt,hm,ph,fg,wg,bdg,scr,fgo,psr,fld,fie,fil,wo,ps,sm,rhd,wf,wc/sc,cle,am,fch,sw,flc,mh,vt,s,ls,cld,cpc,rc,rhs,fio,gdr,gbi,dv,ds,gbi,gdr,fio,rhs,rc,cpc,cld,ls,s,vt,mh,flc,sw,fch,am,cle,sc/svc,vb,ch,pig,cg,pg,hg,og,cst,sbo,sr,gos,l,fwc,gs,fid,wdm,gg,vg,wdm,fid,gs,fwc,l,gos,sr,sbo,cst,og,hg,pg,cg,pig,ch,vb,svc/gch,sd,rus,rw,ag,flg,ltg,ldr,bo,wid,fp,rbi,ok,pck,wd,fdr,cog,km,phm,cog,fdr,wd,pck,ok,rbi,fp,wid,bo,rdr,rit,flg,ag,rw,rus,sd,gch/rvc,we,td,fsw,fwo,rdm,fod,ms,rp,rsr,ssp,gd,rtg,rbe,bd,swr,svg,nk,de,svg,gog,ns,rbe,rtg,gd,ssp,rsr,rp,ms,fod,rdm,fwo,fsw,td,fel,rvc/ic,ts,rr,w,fd,lme,t,bc,rh,fdm,ed,cdv,fde,fk,rs,lg,glg,k,cp,glg,rig,rs,fk,fde,wdv,ed,fdm,rh,bc,t,rme,fd,w,rr,wt,ic 0";

int main() {
    /*
    std::cout << "0\n";
    GameState gametest = TSFEN_init(initial);
    std::cout << "0\n";
    int sente = 0;
    int gote = 0;
    for (int i = 0; i < 36; ++i) {
        for (int j = 0; j < 36; ++j) {
            std::string piece = std::get<0>(gametest.pieces[i][j]);
            if (piece != "") {
                if (std::get<1>(gametest.pieces[i][j])) {
                    sente++;
                } else {
                    gote++;
                }
            }
        }
    }
    std::cout << "Sente pieces: " << sente << "\n";
    std::cout << "Gote pieces: " << gote << "\n";
    std::vector<std::vector<std::string>> moves = generateMoves(gametest);
    std::set<std::string> pieces;
    for (auto& move : moves) {
        std::string piecetype = std::get<0>(gametest.pieces[stringToSquare(move[0]).first][stringToSquare(move[0]).second]);
        pieces.insert(piecetype);
    }
    std::map<std::string, int> pieceCounts;
    for (auto& piece : pieces) {
        pieceCounts[piece] = 0;
    }
    for (auto& move : moves) {
        std::string piecetype = std::get<0>(gametest.pieces[stringToSquare(move[0]).first][stringToSquare(move[0]).second]);
        pieceCounts[piecetype]++;
    }
    for (auto& [piece, count] : pieceCounts) {
        std::cout << piece << ": " << count << "\n";
    }
    std::cout << moves.size();
    return 0;
    */
    std::tuple<std::string, bool, bool> vals[36][36];
    GameState game = GameState(vals, true);
    bool side = true; // true for sente, false for gote
    std::string input;
    while(std::getline(std::cin, input)) {
        std::vector<std::string> commands = splitBySpaces(input);
        if (!commands.size()) continue;
        if (commands[0] == "quit") {
            std::cout << "quit" << std::endl;
            return 0;
        }
        if (commands[0] == "atsiinit") {
            std::cout << "atsiok" << std::endl;;
            continue;
        }
        if (commands[0] == "identify") {
            std::cout << "info NaruhodoSakana" << std::endl;;
            continue;
        }
        if (commands[0] == "time") {
            continue;
        }
        if (commands[0] == "player") {
            side = (commands[1] == "0");
            continue;
        }
        if (commands[0] == "startgame") {
            if (commands[1] == "initial") {
                game = TSFEN_init(initial);
            } else {
                game = TSFEN_init(commands[1]);
            }
            if (side) {
                std::vector<std::string> move = searchBestMove(game);
                std::cout << "move ";
                for (auto& cmd : move) {
                    std::cout << cmd << " ";
                }
                std::cout << std::endl;;
                makeMove(game, move);
                std::cout << "eval " << evalfunc(game) << std::endl;;
            }
            continue;
        }
        if (commands[0] == "win") {
            continue;
        }
        if (commands[0] == "draw") {
            continue;
        }
        if (commands[0] == "loss") {
            continue;
        }
        if (commands[0] == "opmove") {
            int k = commands.size();
            std::vector<std::string> moveCommands;
            for (int i = 1; i < k - 2; ++i) {
                moveCommands.push_back(commands[i]);
            }
            makeMove(game, moveCommands);
            std::vector<std::string> move = searchBestMove(game);
            std::cout << "move ";
            for (auto& cmd : move) {
                std::cout << cmd << " ";
            }
            std::cout << std::endl;;
            makeMove(game, move);
            std::cout << "eval " << evalfunc(game) << std::endl;;
            continue;
        }
        if (commands[0] == "setparam") {
            std::cout << "Engine lacks parameters" << std::endl;;
            continue;
        }
    }
    return 0;
}