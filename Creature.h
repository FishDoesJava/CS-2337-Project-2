#include "MoveInfo.h"
 

#ifndef CREATURE_H
#define CREATURE_H

class Creature {
public:
	virtual char move(const MoveInfo& info) = 0;
	virtual char breed(const MoveInfo& info) = 0;
};

#endif