#include "ClientHandler.h"
#include "GDataFactory.h"
ClientHandler::ClientHandler(Device_Type dt):peer_(nullptr),m_pDeviceType(std::move(dt))
{
}

int ClientHandler::connect(const char * ip, u_short port)
{

	ACE_INET_Addr remote_addr(port, ip);
	ACE_SOCK_Connector connector;

	peer_.close();
	peer_.set_handle(ACE_INVALID_HANDLE);

	if (connector.connect(peer_, remote_addr) == -1) {
		ACE_DEBUG((LM_ERROR, ACE_TEXT("Connect  failed:%m\n")));
		return -1;
	}

	ACE_Reactor::instance()->register_handler(
		this, ACE_Event_Handler::READ_MASK);
	return 0;
}

int ClientHandler::handle_input(ACE_HANDLE fd)
{
	char buffer[1024];
	ssize_t bytes = peer_.recv(buffer, sizeof(buffer) - 1);

	if (bytes <= 0) {
		ACE_Reactor::instance()->remove_handler(
			this, ACE_Event_Handler::ALL_EVENTS_MASK);
		delete this;
		return -1;
	}

	buffer[bytes] = '\0';
	//ACE_DEBUG((LM_INFO, ACE_TEXT("Received from scanner: %s\n"), buffer));
	switch (m_pDeviceType)
	{
		case Device_Type::Scanner:
		{
			
			//std::shared_ptr<GDataFactory> cf = std::make_shared<GDataFactory>();
			std::function<void(const char*)> classBindAddFunc = std::bind(&GDataFactory::rev_from_scanner, GDataFactory::get_instance(), std::placeholders::_1);
			classBindAddFunc(buffer);
			break;
		}
		case Device_Type::DivideBoard:
		{
			std::cout << "rev from divide board:" << buffer << endl;
			break;
		}
		case Device_Type::InsertMachine:
		{
			std::cout << "rev from insert machine:" << buffer << endl;
			break;
		}
		case Device_Type::FrontCCD:
		{
			std::cout << "rev from front ccd:" << buffer << endl;
			break;
		}
		case Device_Type::WaveSoldering:
		{
			std::cout << "rev from front wave soldering:" << buffer << endl;
			break;
		}
		case Device_Type::BackAOI:
		{
			std::cout << "rev from front back aoi:" << buffer << endl;
			break;
		}
		case Device_Type::GlueMachine:
		{
			std::cout << "rev from front glue machine:" << buffer << endl;
			break;
		}
		default:
			break;
	}

	return 0;
}

ACE_HANDLE ClientHandler::get_handle() const
{
	return peer_.get_handle();
}

ssize_t ClientHandler::send_data_to_server(const char * data)
{
	// ·¢ËÍ²âÊÔÏûÏ¢
	const char* msg = data;
	return peer_.send(msg, ACE_OS::strlen(msg));
}
