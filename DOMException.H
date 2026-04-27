#pragma once

#include <string>
#include "NodeList.H"

namespace dom
{	
	enum class DOMExceptionType
	{
		WRONG_DOCUMENT_ERR,
		INUSE_ATTRIBUTE_ERR,
		INDEX_SIZE_ERR,
		NOT_FOUND_ERR,
		NO_MODIFICATION_ALLOWED_ERR,
		INVALID_CHARACTER_ERR,
		HIERARCHY_REQUEST_ERR,
		BUILDER_ALREADY_IN_USE,
		BUILDER_LACKING_DOCUMENT,
		PROXY_HYDRATION_FAILURE,
		STATE_ERROR
	};
	class DOMException
	{
	private:
		DOMExceptionType reason;
		std::string	description;
	public:
		DOMException(DOMExceptionType r, const std::string& d);

		virtual ~DOMException();

		DOMExceptionType getReason(void);
		const std::string& getDescription(void);

		
	};
};
