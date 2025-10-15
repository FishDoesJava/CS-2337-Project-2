#include "Beetle.h"

char Beetle::move(const MoveInfo& info) {
    if (info.nearestTargetDir == 'X') return 'X';
    switch (info.nearestTargetDir) {
    case 'N': return 'N';
    case 'S': return 'S';
    case 'E': return 'E';
    case 'W': return 'W';
    default:  return 'X';
    }
}

char Beetle::breed(const MoveInfo& info) {
    if (info.emptyN) return 'N';
    else if (info.emptyE) return 'E';
    else if (info.emptyS) return 'S';
    else if (info.emptyW) return 'W';
    return 'X';
}