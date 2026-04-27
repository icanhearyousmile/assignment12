cmake_minimum_required (VERSION 3.23)
project (Patterns)

add_executable(Patterns Test.C)
set_property(TARGET Patterns PROPERTY CXX_STANDARD 20)
target_sources(Patterns PUBLIC
	Attr.C
	Attr.H
	AttrImpl.C
	AttrImpl.H
	Document.C
	Document.H
	DocumentImpl.C
	DocumentImpl.H
	Element.C
	Element.H
	ElementImpl.C
	ElementImpl.H
	NamedNodeMap.C
	NamedNodeMap.H
	Node.C
	Node.H
	NodeImpl.C
	NodeImpl.H
	NodeList.H
	Test.C
	Text.C
	Text.H
	TextImpl.C
	TextImpl.H
	XMLSerializer.C
	XMLSerializer.H
	XMLTokenizer.C
	XMLTokenizer.H
	XMLValidator.C
	XMLValidator.H
	Builder.H
	Builder.C
	TokenDirector.H
	TokenDirector.C
	ProxyElement.H
	ProxyElement.C
	ProxyElementImpl.H
	ProxyElementImpl.C
	DOMException.C
	DOMException.H
	VisitorInterface.H
	VisitorInterface.C
	ComponentInterface.H
	ComponentInterface.C
	ConcreteVisitor.H
	ConcreteVisitor.C
	ConcreteVisitorMinimal.H
	ConcreteVisitorMinimal.C
	StateInterface.H
	StateInterface.C
	Context.H
	Context.C
	InsideElementState.H
	InsideElementState.C
	InsideAttrState.H
	InsideAttrState.C
	StartingState.H
	StartingState.C
	)
