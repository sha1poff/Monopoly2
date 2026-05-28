#pragma once
#include "pch.h"
#include "Cell.h"


class Field
{
private:
	std::vector<std::unique_ptr<Cell>> cells;
public:
	Field();
	Cell* GetCell(int index);
};

