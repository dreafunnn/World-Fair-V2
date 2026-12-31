#pragma once
#include "production.hpp"
#include "arches.hpp"
#include "columns.hpp"
#include "canyon.hpp"
#include "lagoon.hpp"
#include "lock.hpp"
#include "illuminations.hpp"
#include "cupola.hpp"
#include "platform.hpp"
#include "entrance.hpp"
#include "aerial.hpp"
static void makeShot(int id,Film &f,float t,float duration){
    Set s(f,t,duration);
    switch(id){
    case 7: aerial(f,t);break;
    case 1: entrance::arrival(s);break;
    case 12: exhibit::wide(s);break;
    case 20: cupola(f,t);break;
    case 9: lights::ages(s,false);break;
    case 18: lights::ages(s,true);break;
    case 8: entrance::finale(s);break;
    case 19: lockFlight(f,t);break;
    case 2: gardens::energy(s);break;
    case 4: gardens::universe(s);break;
    case 5: gardens::fineArts(s);break;
    case 16: gardens::hort(s);break;
        case 3: archway::through(s);break;
        case 6: columns(f,t);break;
        case 15: canyon(f,1-t);break;
    }
}
