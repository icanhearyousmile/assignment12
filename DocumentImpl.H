#pragma once

#include "Document.H"
#include <string>
#include "XMLTokenizer.H"

namespace dom
{
	class Element;
	class Text;
	class Attr;
	class Node;
	
	class DocumentImpl
	{
	private:
		Document* pimplOuter{ nullptr };
	public:
		DocumentImpl(Document* outer);

		virtual ~DocumentImpl();

		virtual Element* createProxyElement(XMLToken token);
		virtual Element* createElement(const std::string& tagName);
		virtual Text* createTextNode(const std::string& data);
		virtual Attr* createAttribute(const std::string& name);
		virtual Element* getDocumentElement();
	};
}