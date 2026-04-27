#pragma once
#include "VisitorInterface.H"
#include <string>
#include <fstream>
namespace dom
{
	class ConcreteVisitor : public virtual VisitorInterface
	{
	private:
		std::fstream file;
		int indentationLevel;
	public:
		ConcreteVisitor(const std::string& filename);
		virtual ~ConcreteVisitor();
		virtual void VisitAttribute(Attr* element);
		virtual void VisitDocument(Document* element);
		virtual void VisitElement(Element* element);
		virtual void VisitText(Text* element);
	};
}