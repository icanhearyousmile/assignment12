#pragma once

#include <string>
#include "XMLTokenizer.H"
#include "Element.H"
#include <memory>
#include <queue>

namespace dom
{
	class ProxyElementImpl;	
	class Document;
	class ProxyElement : public virtual Element
	{
	private:
		std::unique_ptr<ProxyElementImpl> impl;
	public:
		ProxyElement(XMLToken token, Document* document);
		virtual ~ProxyElement();
		virtual void AddPendingToken(XMLToken token);
		virtual NodeList* getChildNodes();
		virtual bool IsInitialized();
		virtual void Initialize();
		virtual const std::string& getTagName();
		virtual std::queue<XMLToken>& GetPendingTokens();
		virtual void ClearPendingTokens();
		virtual void Accept(VisitorInterface* visitor) override;
	};
};