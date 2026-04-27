#pragma once
#include "StateInterface.H"

class InsideAttrState : public virtual StateInterface
{

public:
	InsideAttrState();
	virtual ~InsideAttrState();

	virtual void AddElement(XMLToken token) override;
	virtual void CloseElement() override;
	virtual void AddAttribute(XMLToken token) override;
	virtual void SetAttributeValue(XMLToken token) override;
	virtual void AddText(XMLToken token) override;
};