#include "XMLSerializer.H"
#include "ConcreteVisitor.H"
#include "ConcreteVisitorMinimal.H"
#include "Document.H"
#include "Element.H"
#include "Attr.H"
#include "Text.H"
XMLSerializer::XMLSerializer(const std::string& filename)
{
	visitor = std::make_unique<dom::ConcreteVisitor>(filename);
}
XMLSerializer::XMLSerializer()
{
}
XMLSerializer::~XMLSerializer()
{
}
void XMLSerializer::serialize(dom::Node * node)
{
	if (dynamic_cast<dom::Document *>(node) != 0 && visitor)
	{
		dynamic_cast<dom::Document*>(node)->Accept(visitor.get());
	}	
}
XMLSerializerMinimal::XMLSerializerMinimal(const std::string& filename)
{
	//visitor = std::make_unique<dom::ConcreteVisitor>(filename);
	visitor = std::make_unique<dom::ConcreteVisitorMinimal>(filename);
}
XMLSerializerMinimal::~XMLSerializerMinimal()
{

}
