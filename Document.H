#pragma once

#include "XMLTokenizer.H"
#include "Node.H"
#include "ComponentInterface.H"
#include <string>

namespace dom
{	
	class Element;
	class Text;
	class Attr;
	class DocumentImpl;

	class Document : public virtual Node, public virtual ComponentInterface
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
		virtual void Accept(VisitorInterface* visitor) override;
	};
};

