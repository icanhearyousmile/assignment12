#include "TokenDirector.H"
#include "ProxyElement.H"
#include "Builder.H"

TokenDirector::TokenDirector(const std::string& filename)
{
	printf("File:  '%s'\n", filename.c_str());
	tokenizer = std::make_unique<XMLTokenizer>(filename);
	pendingTokens.clear();
}
TokenDirector::~TokenDirector()
{

}
void TokenDirector::StartDocument(dom::Document* document)
{
	auto& builder = Builder::GetInstance();
	builder.SetDocument(document);
	
	std::unique_ptr<XMLToken> token = nullptr;
	XMLToken::TokenTypes currentTokenType;
	do
	{
		token = tokenizer->getNextToken();
		currentTokenType = token->getTokenType();

		pendingTokens.emplace_back(std::move(token));
		if (currentTokenType == XMLToken::TAG_END || currentTokenType == XMLToken::NULL_TAG_END || currentTokenType == XMLToken::VALUE)
		{
			//printf("ProcessCurrentPendingTokens Start\n");
			ProcessTokens(pendingTokens);
			//printf("ProcessCurrentPendingTokens End\n");
			pendingTokens.clear();
		}
	} while (currentTokenType != XMLToken::NULL_TOKEN);
}
void TokenDirector::HydrateNode(dom::Node* node)
{
	//printf("TokenDirector HydrateNode\n");

	auto& builder = Builder::GetInstance();
	builder.SetDocument(node->getOwnerDocument());
	auto proxy = dynamic_cast<dom::ProxyElement*>(node);
	if (proxy == nullptr)
	{
		throw dom::DOMException(dom::DOMExceptionType::PROXY_HYDRATION_FAILURE, "Attempted to hydrate something that wasn't a proxy.");
	}
	if (proxy->IsInitialized())
	{
		throw dom::DOMException(dom::DOMExceptionType::PROXY_HYDRATION_FAILURE, "Attempted to hydrate something That's already initialized.");
	}
	auto pendingTokens = proxy->GetPendingTokens();
	auto frontToken = pendingTokens.front();
	if (frontToken.getTokenType() != XMLToken::TokenTypes::ELEMENT)
	{
		throw dom::DOMException(dom::DOMExceptionType::PROXY_HYDRATION_FAILURE, "Front pending token wasn't the element token.");
	}
	proxy->setNodeName(frontToken.getToken());
	pendingTokens.pop();
	std::vector<std::unique_ptr<XMLToken>> tokensToProcess;
	while(!pendingTokens.empty())
	{
		frontToken = pendingTokens.front();
		tokensToProcess.emplace_back(std::make_unique<XMLToken>(frontToken.getToken(), frontToken.getTokenType()));
		pendingTokens.pop();
	}
	builder.SetCurrentElement(node);
	proxy->Initialize();
	ProcessTokens(tokensToProcess);
	builder.ConstructDom();
	
}
void TokenDirector::ProcessTokens(const std::vector<std::unique_ptr<XMLToken>>& tokens)
{
	auto& builder = Builder::GetInstance();
	bool skipTags = false;
	for (auto& token : tokens)
	{
		std::string tokenString = token->getToken().size() == 0 ? "" : token->getToken();
		printf("\t%s = '%s'\n", token->toString(), tokenString.c_str());
		if (skipTags)
		{
			if (token->getTokenType() == XMLToken::TAG_END || token->getTokenType() == XMLToken::PROLOG_END)
			{
				skipTags = false;
			}
			continue;
		}

		if (token->getTokenType() == XMLToken::PROLOG_START)
		{
			//We don't actually care about the xml prolog
			skipTags = true;
			continue;
		}
		if (token->getTokenType() == XMLToken::TAG_CLOSE_START)
		{
			builder.CloseElement();
			skipTags = true;
			continue;
		}
		switch (token->getTokenType())
		{
		case XMLToken::NULL_TAG_END:
		{
			builder.CloseElement();
		}
		break;
		case XMLToken::ELEMENT:
		{
			builder.AddElement(*token.get());
		}
		break;
		case XMLToken::ATTRIBUTE:
		{
			builder.AddAttribute(*token.get());
		}
		break;
		case XMLToken::ATTRIBUTE_VALUE:
		{
			builder.SetAttributeValue(*token.get());
		}
		break;
		case XMLToken::VALUE:
		{
			builder.AddText(*token.get());
		}
		break;
		}

	}
}

dom::Document* TokenDirector::ConstructDom()
{
	return Builder::GetInstance().ConstructDom();
}