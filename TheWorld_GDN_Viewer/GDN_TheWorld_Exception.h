#pragma once

#include "framework.h"

#include <string>
#include <exception>

using namespace std;

namespace godot
{
	class GDN_TheWorld_Exception : public exception
	{
	public:
		THEWORLD_API GDN_TheWorld_Exception(const char* function, const char* message = nullptr, const char* message2 = nullptr, int rc = 0)
		{
			m_exceptionName = "MapManagerException";
			if (message == nullptr || strlen(message) == 0)
				m_message = "MapManager Generic Exception - C++ Exception";
			else
			{
				if (message2 == nullptr || strlen(message2) == 0)
				{
					m_message = message;
				}
				else
				{
					m_message = message;
					m_message += " - ";
					m_message += message2;
					m_message += " - rc=";
					m_message += std::to_string(rc);
				}
			}
		};
		THEWORLD_API ~GDN_TheWorld_Exception() override {};

		[[nodiscard]] const char* what() const throw () override
		{
			return m_message.c_str();
		}

		[[nodiscard]] const char* exceptionName() const
		{
			return m_exceptionName.c_str();
		}
	private:
		std::string m_message;

	protected:
		std::string m_exceptionName;
	};

	//class MapManagerExceptionWrongInput : public MapManagerException
	//{
	//public:
	//	THEWORLD_API MapManagerExceptionWrongInput(const char* function, const char* message = NULL) : MapManagerException(function, message) { m_exceptionName = "MapManagerExceptionWrongInput"; };
	//};

	//class MapManagerExceptionUnexpectedError : public MapManagerException
	//{
	//public:
	//	THEWORLD_API MapManagerExceptionUnexpectedError(const char* function, const char* message = NULL) : MapManagerException(function, message) { m_exceptionName = "MapManagerExceptionUnexpectedError"; };
	//};

	//class MapManagerExceptionDuplicate : public MapManagerException
	//{
	//public:
	//	THEWORLD_API MapManagerExceptionDuplicate(const char* function, const char* message = NULL) : MapManagerException(function, message) { m_exceptionName = "MapManagerExceptionDuplicate"; };
	//};

	//class MapManagerExceptionDBException : public MapManagerException
	//{
	//public:
	//	THEWORLD_API MapManagerExceptionDBException(const char* function, const char* message = NULL, const char* message2 = NULL, int rc = 0) : MapManagerException(function, message, message2, rc) { m_exceptionName = "MapManagerExceptionDBException"; };
	//};
}
