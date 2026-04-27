#include "ConcreteVisitor.H"
#include "Attr.H"
#include "Element.H"
#include "Document.H"
#include "Text.H"
#include <ios>
namespace dom
{
	ConcreteVisitor::ConcreteVisitor(const std::string& filename) : indentationLevel(0), file(filename.c_str(), std::ios_base::out)
	{
	}
	ConcreteVisitor::~ConcreteVisitor()
	{
	}
	void ConcreteVisitor::VisitAttribute(dom::Attr* element)
	{
		file << " " << element->getName() << "=\"" << element->getValue() << "\"";
	}
	void ConcreteVisitor::VisitDocument(dom::Document* element)
	{
		file << "<? xml version=\"1.0\" encoding=\"UTF-8\"?>";
		file << "\n";
		element->getDocumentElement()->Accept(this);
	}
	void ConcreteVisitor::VisitElement(dom::Element* element)
	{
		for (int i = 0; i < indentationLevel; i++)
		{
			file << "\t";
		}
		file << "<" << element->getTagName();

		int	attrCount = 0;

		for (dom::NamedNodeMap::iterator i = element->getAttributes()->begin();
			i != element->getAttributes()->end();
			i++)
		{
			dynamic_cast<dom::Attr*>(*i)->Accept(this);
			attrCount++;
		}

		if (attrCount > 0)
		{
			file << " ";
		}

		if (element->getChildNodes()->size() == 0)
		{
			file << "/>";
			file << "\n";
		}
		else
		{
			file << ">";
			file << "\n";
			indentationLevel++;

			for (dom::NodeList::iterator i = element->getChildNodes()->begin();
				i != element->getChildNodes()->end();
				i++)
				if (dynamic_cast<dom::Element*>(*i) != 0)
				{
					dynamic_cast<dom::Element*>(*i)->Accept(this);
				}
				else if (dynamic_cast<dom::Text*>(*i) != 0)
				{
					dynamic_cast<dom::Text*>(*i)->Accept(this);
				}

			indentationLevel--;
			for (int i = 0; i < indentationLevel; i++)
			{
				file << "\t";
			}
			file << "</" << element->getTagName() + ">";
			file << "\n";
		}
	}
	void ConcreteVisitor::VisitText(dom::Text* element)
	{
		for (int i = 0; i < indentationLevel; i++)
		{
			file << "\t";
		}
		file << element->getData();
		file << "\n";
	}
}