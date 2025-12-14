#pragma once
#include <string>
#include "DSA/MyVector.h"

std::string GuiCin(const char* title);
void GuiCout(std::string msg);
void GuiShowPopulationPyramid(const MyVector<int>& maleGroup, const MyVector<int>& femaleGroup, int totalPop);
void GuiShowMarriageChart(const MyVector<double>& maleRates, const MyVector<double>& femaleRates);
void GuiShowIncomeChart(const MyVector<double>& avgIncomes, double maxIncome);
int GuiMenu(const char* title, const MyVector<std::string>& options);

bool GuiShowLogin(std::string& outID, std::string& outPass);