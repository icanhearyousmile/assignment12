#pragma once
#include "DOMException.H"
#include <string>

class Context;
class XMLToken;

class StateInterface
{    
protected:
    Context* context;

public:
    StateInterface();
    virtual ~StateInterface();

    void SetContext(Context* newContext);
	
	virtual void AddElement(XMLToken token) = 0;
	virtual void CloseElement() = 0;
	virtual void AddAttribute(XMLToken token) = 0;
	virtual void SetAttributeValue(XMLToken token) = 0;
	virtual void AddText(XMLToken token) = 0;
};