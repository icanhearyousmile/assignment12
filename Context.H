#pragma once
#include <memory>
#include <stack>
class StateInterface;
class XMLToken;
namespace dom
{
	class Document;
	class Node;
}
class Context 
{
private:    
	friend class StartingState;
	friend class InsideElementState;
	friend class InsideAttrState;
protected:
	std::unique_ptr<StateInterface> currentState;
	dom::Document* currentDocument{ nullptr };
	std::stack<dom::Node*> currentNodeHierarchy;
public:
    Context();
    virtual ~Context();
    void TransitionTo(std::unique_ptr<StateInterface> state);
	virtual void AddElement(XMLToken token) = 0;
	virtual void CloseElement();
	virtual void AddAttribute(XMLToken token) = 0;
	virtual void SetAttributeValue(XMLToken token) = 0;
	virtual void AddText(XMLToken token) = 0;
};