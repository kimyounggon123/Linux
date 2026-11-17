#include "DebugInformation.hpp"
DebugPage debug;


DebugPage::DebugPage(): isDebugMode(false), ErrorCount(0) {}


void DebugPage::IncreseError() {ErrorCount.fetch_add(1);}
const uint32_t DebugPage::GetErrorCount() {return ErrorCount.load();}

void DebugPage::TurnDebugMode(bool turn) {isDebugMode = turn;}
bool DebugPage::IsDebugModeOn() {return isDebugMode;}