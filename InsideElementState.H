#pragma once
#include "StateInterface.H"

class InsideElementState : public virtual StateInterface
{

public:
	InsideElementState();
	virtual ~InsideElementState();

	virtual void AddElement(XMLToken token) override;
	virtual void CloseElement() override;
	virtual void AddAttribute(XMLToken token) override;
	virtual void SetAttributeValue(XMLToken token) override;
	virtual void AddText(XMLToken token) override;
};