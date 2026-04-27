#pragma once

#include <memory>
#include <stack>
#include "Document.H"
#include "XMLTokenizer.H"

class TokenDirector
{
private:
	std::unique_ptr<XMLTokenizer> tokenizer;
	std::vector<std::unique_ptr<XMLToken>> pendingTokens;
public:	
	TokenDirector(const std::string& filename);
	~TokenDirector();
	void StartDocument(dom::Document* document);
	static void ProcessTokens(const std::vector<std::unique_ptr<XMLToken>>& tokens);
	static void HydrateNode(dom::Node* node);
	dom::Document* ConstructDom();
};