#pragma once
#include <string>
#include "Context.H"

class Builder : public virtual Context
{
private:	
	Builder();	
public:	
	static Builder& GetInstance();
	~Builder();
	Builder(Builder const&) = delete;
	void operator=(Builder const&) = delete;
	void SetDocument(dom::Document* document);
	void SetCurrentElement(dom::Node* newNode);
	void AddElement(std::string elementName);
	virtual void AddElement(XMLToken token) override;
	virtual void CloseElement() override;
	void AddAndCloseElement(std::string elementName);
	void AddAndCloseElement(XMLToken token);
	void AddAttribute(std::string attributeName);
	virtual void AddAttribute(XMLToken token) override;
	void SetAttributeValue(std::string attributeValue);
	virtual void SetAttributeValue(XMLToken token) override;
	void AddText(std::string textValue);
	virtual void AddText(XMLToken token) override;
	dom::Document* ConstructDom();
};
