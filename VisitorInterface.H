#pragma once
namespace dom
{
	class Attr;
	class Document;
	class Element;
	class Text;
	class VisitorInterface {
	public:
		VisitorInterface();
		virtual ~VisitorInterface();
		virtual void VisitAttribute(Attr* element) = 0;
		virtual void VisitDocument(Document* element) = 0;
		virtual void VisitElement(Element* element) = 0;
		virtual void VisitText(Text* element) = 0;
	};
}