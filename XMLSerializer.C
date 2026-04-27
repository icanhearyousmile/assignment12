#include "XMLSerializer.H"

#include "Document.H"
#include "Element.H"
#include "Attr.H"
#include "Text.H"

void XMLSerializer::serializeIndentation()
{
	for (int i = 0; i < indentationLevel; i++)
	{
		file << "\t";
	}
}

void XMLSerializer::serializeDocument(dom::Node* node)
{
	file << "<? xml version=\"1.0\" encoding=\"UTF-8\"?>";
	serializeNewline();
	serialize(dynamic_cast<dom::Document*>(node)->getDocumentElement());
}
void XMLSerializer::serializeNewline()
{
	file << "\n";
}
void XMLSerializer::serializeAttributeSpace()
{
	file << " ";
}

void XMLSerializer::serializeElement(dom::Node* node)
{
	serializeIndentation();
	file << "<" << dynamic_cast<dom::Element*>(node)->getTagName();

	int	attrCount = 0;

	for (dom::NamedNodeMap::iterator i = dynamic_cast<dom::Element*>(node)->getAttributes()->begin();
		i != dynamic_cast<dom::Element*>(node)->getAttributes()->end();
		i++)
	{
		serialize(*i);
		attrCount++;
	}

	if (attrCount > 0)
	{
		serializeAttributeSpace();
	}

	if (dynamic_cast<dom::Element*>(node)->getChildNodes()->size() == 0)
	{
		file << "/>";
		serializeNewline();
	}
	else
	{
		file << ">";
		serializeNewline();
		indentationLevel++;

		for (dom::NodeList::iterator i = dynamic_cast<dom::Element*>(node)->getChildNodes()->begin();
			i != dynamic_cast<dom::Element*>(node)->getChildNodes()->end();
			i++)
			if (dynamic_cast<dom::Element*>(*i) != 0 || dynamic_cast<dom::Text*>(*i) != 0)
				serialize(*i);

		indentationLevel--;
		serializeIndentation();
		file << "</" << dynamic_cast<dom::Element*>(node)->getTagName() + ">";
		serializeNewline();
	}
}
void XMLSerializer::serializeAttribute(dom::Node* node)
{
	file << " " << dynamic_cast<dom::Attr*>(node)->getName() << "=\"" << dynamic_cast<dom::Attr*>(node)->getValue() << "\"";
}
void XMLSerializer::serializeText(dom::Node* node)
{
	serializeIndentation();
	file << dynamic_cast<dom::Text*>(node)->getData();
	serializeNewline();
}

void XMLSerializer::serialize(dom::Node * node)
{
	if (dynamic_cast<dom::Document *>(node) != 0)
	{
		serializeDocument(node);
	}
	else if (dynamic_cast<dom::Element *>(node) != 0)
	{
		serializeElement(node);
	}
	else if (dynamic_cast<dom::Attr *>(node) != 0)
	{
		serializeAttribute(node);
	}
	else if (dynamic_cast<dom::Text *>(node) != 0)
	{
		serializeText(node);
	}
}
