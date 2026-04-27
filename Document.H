#pragma once

#include <string>
#include "XMLTokenizer.H"
#include "Node.H"

namespace dom
{	
	class Element;
	class Text;
	class Attr;
	class DocumentImpl;

	class Document : public virtual Node
	{
	private:
		std::unique_ptr<DocumentImpl> impl;
	public:
		Document();
		virtual ~Document();
		virtual Element* createProxyElement(XMLToken token);
		virtual Element* createElement(const std::string & tagName);
		virtual Text* createTextNode(const std::string & data);
		virtual Attr* createAttribute(const std::string & name);
		virtual Element* getDocumentElement();
	};
};

