#pragma once
#include "StateInterface.H"

class StartingState : public virtual StateInterface
{

public:
	StartingState();
	virtual ~StartingState();

	virtual void AddElement(XMLToken token) override;
	virtual void CloseElement() override;
	virtual void AddAttribute(XMLToken token) override;
	virtual void SetAttributeValue(XMLToken token) override;
	virtual void AddText(XMLToken token) override;
};