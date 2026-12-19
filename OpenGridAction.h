#pragma once
#include "Action.h"
class OpenGridAction : public Action
{
private:
    string filename;
public:
    OpenGridAction(ApplicationManager* pApp);
    virtual void ReadActionParameters();
    virtual void Execute();
	~OpenGridAction();
};

