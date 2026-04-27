#include "Builder.H"
#include "ProxyElement.H"
#include "Document.H"
#include "Element.H"
#include "Attr.H"
#include "Text.H"
#include "StateInterface.H"
Builder::Builder()
{	
}
Builder::~Builder()
{
}
Builder& Builder::GetInstance()
{
	static Builder instance; // Modern C++ (since C++11) way to create a singleton.  Instantiated on first use.
	return instance;
}
void Builder::SetDocument(dom::Document* document)
{
	if (currentDocument)
	{
		throw dom::DOMException(dom::DOMExceptionType::BUILDER_ALREADY_IN_USE, "Builder Already processing a document.");
	}
	currentDocument = document;
}
void Builder::SetCurrentElement(dom::Node* newNode)
{
	if (!currentDocument)
	{
		throw dom::DOMException(dom::DOMExceptionType::BUILDER_LACKING_DOCUMENT, "Builder lacks a document!");
	}
	currentNodeHierarchy.push(newNode);
}
void Builder::AddElement(std::string elementName)
{
	AddElement(XMLToken(elementName, XMLToken::TokenTypes::ELEMENT));
}
void Builder::AddElement(XMLToken token)
{
	currentState->AddElement(token);	
}
void Builder::CloseElement()
{	
	currentState->CloseElement();
	Context::CloseElement();
}
void Builder::AddAndCloseElement(std::string elementName)
{
	AddAndCloseElement(XMLToken(elementName, XMLToken::TokenTypes::ELEMENT));
}
void Builder::AddAndCloseElement(XMLToken token)
{
	currentState->AddElement(token);
	CloseElement();	
}
void Builder::AddAttribute(std::string attributeName)
{
	AddAttribute(XMLToken(attributeName, XMLToken::TokenTypes::ATTRIBUTE));
}
void Builder::AddAttribute(XMLToken token)
{
	currentState->AddAttribute(token);
}
void Builder::SetAttributeValue(std::string attributeValue)
{
	SetAttributeValue(XMLToken(attributeValue, XMLToken::TokenTypes::ATTRIBUTE_VALUE));
}
void Builder::SetAttributeValue(XMLToken token)
{
	currentState->SetAttributeValue(token);
}

void Builder::AddText(std::string textValue)
{
	AddText(XMLToken(textValue, XMLToken::TokenTypes::VALUE));
}
void Builder::AddText(XMLToken token)
{
	currentState->AddText(token);
}
dom::Document* Builder::ConstructDom()
{
	dom::Document* returnVal = currentDocument;
	while (!currentNodeHierarchy.empty())
	{
		currentNodeHierarchy.pop();
	}
	currentDocument = nullptr;
	return returnVal;
}