#include "Ant.h"

char Ant::move(const MoveInfo& info) {
    if (info.nearestTargetDir == 'X') return 'X';
    switch (info.nearestTargetDir) {
    case 'N': return 'S';
    case 'S': return 'N';
    case 'E': return 'W';
    case 'W': return 'E';
    default:  return 'X';
    }
}

char Ant::breed(const MoveInfo& info) {
    if (info.emptyN) return 'N';
    else if (info.emptyE) return 'E';
    else if (info.emptyS) return 'S';
    else if (info.emptyW) return 'W';
    return 'X';
}
