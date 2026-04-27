#include "Builder.H"
#include "ProxyElement.H"
#include "Document.H"
#include "Element.H"
#include "Attr.H"
#include "Text.H"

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
	dom::Node* newNode;
	if (currentNodeHierarchy.empty())
	{
		newNode = currentDocument->createElement(token.getToken());
		currentDocument->appendChild(newNode);
	}
	else
	{
		newNode = currentDocument->createProxyElement(token);
		currentNodeHierarchy.top()->appendChild(newNode);
	}
	currentNodeHierarchy.push(newNode);
}
void Builder::CloseElement()
{
	auto proxy = dynamic_cast<dom::ProxyElement*>(currentNodeHierarchy.top());
	if (proxy && !proxy->IsInitialized())
	{
		proxy->AddPendingToken(XMLToken("", XMLToken::TokenTypes::TAG_CLOSE_START));
	}	
	currentNodeHierarchy.pop();
}
void Builder::AddAndCloseElement(std::string elementName)
{
	AddAndCloseElement(XMLToken(elementName, XMLToken::TokenTypes::ELEMENT));
}
void Builder::AddAndCloseElement(XMLToken token)
{
	AddElement(token);
	CloseElement();
}
void Builder::AddAttribute(std::string attributeName)
{
	AddAttribute(XMLToken(attributeName, XMLToken::TokenTypes::ATTRIBUTE));
}
void Builder::AddAttribute(XMLToken token)
{
	if (!currentNodeHierarchy.empty())
	{
		auto currentTop = currentNodeHierarchy.top();
		auto proxy = dynamic_cast<dom::ProxyElement*>(currentTop);
		if (proxy && proxy->IsInitialized())
		{
			auto element = dynamic_cast<dom::Element*>(proxy);
			if (element)
			{
				auto newAttribute = currentDocument->createAttribute(token.getToken());
				element->setAttributeNode(newAttribute);
				currentNodeHierarchy.push(newAttribute);
			}
		}
		else
		{
			proxy->AddPendingToken(token);
		}
	}
}
void Builder::SetAttributeValue(std::string attributeValue)
{
	SetAttributeValue(XMLToken(attributeValue, XMLToken::TokenTypes::ATTRIBUTE_VALUE));
}
void Builder::SetAttributeValue(XMLToken token)
{
	if (!currentNodeHierarchy.empty())
	{
		auto currentTop = currentNodeHierarchy.top();
		auto proxy = dynamic_cast<dom::ProxyElement*>(currentTop);
		if (proxy && !proxy->IsInitialized())
		{
			proxy->AddPendingToken(token);
		}
		else 
		{
			currentNodeHierarchy.top()->setNodeValue(token.getToken());
			currentNodeHierarchy.pop();
		}
		
	}
}

void Builder::AddText(std::string textValue)
{
	SetAttributeValue(XMLToken(textValue, XMLToken::TokenTypes::VALUE));
}
void Builder::AddText(XMLToken token)
{
	if (!currentNodeHierarchy.empty())
	{
		auto currentTop = currentNodeHierarchy.top();
		auto proxy = dynamic_cast<dom::ProxyElement*>(currentTop);
		if (proxy && !proxy->IsInitialized())
		{
			proxy->AddPendingToken(token);
		}
		else
		{
			auto newText = currentDocument->createTextNode(token.getToken());
			currentTop->appendChild(newText);
		}
	}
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