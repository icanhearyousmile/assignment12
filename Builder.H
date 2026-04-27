#pragma once

#include <memory>
#include <stack>
#include "Document.H"
#include "XMLTokenizer.H"

class Builder
{
private:
	dom::Document* currentDocument{ nullptr };
	std::stack<dom::Node*> currentNodeHierarchy;	
	Builder();	
public:	
	static Builder& GetInstance();
	~Builder();
	Builder(Builder const&) = delete;
	void operator=(Builder const&) = delete;
	void SetDocument(dom::Document* document);
	void SetCurrentElement(dom::Node* newNode);
	void AddElement(std::string elementName);
	void AddElement(XMLToken token);
	void CloseElement();
	void AddAndCloseElement(std::string elementName);
	void AddAndCloseElement(XMLToken token);	
	void AddAttribute(std::string attributeName);
	void AddAttribute(XMLToken token);
	void SetAttributeValue(std::string attributeValue);
	void SetAttributeValue(XMLToken token);
	void AddText(std::string textValue);
	void AddText(XMLToken token);
	dom::Document* ConstructDom();
};