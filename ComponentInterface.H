#pragma once
namespace dom
{	
	class VisitorInterface;
	class ComponentInterface {
	public:
		ComponentInterface();
		virtual ~ComponentInterface();
		virtual void Accept(VisitorInterface* visitor) = 0;
	};
}