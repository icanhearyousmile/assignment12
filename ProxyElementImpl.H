#pragma once

#include <string>
#include <queue>
#include "XMLTokenizer.H"

namespace dom
{
	class NodeList;
	class Node;	
	class VisitorInterface;
	class ProxyElementImpl
	{
	private:
		Node* pimplOuter{ nullptr };
		bool initialized{ false };
		std::queue<XMLToken> pendingTokens;
	public:
		ProxyElementImpl(XMLToken token, Node* outer);
		virtual ~ProxyElementImpl();
		virtual NodeList* getChildNodes();
		virtual bool IsInitialized();
		virtual void Initialize();
		virtual void AddPendingToken(XMLToken token);
		virtual const std::string& getTagName();
		virtual std::queue<XMLToken>& GetPendingTokens();
		virtual void ClearPendingTokens();
		virtual void Accept(VisitorInterface* visitor);
	};
};


