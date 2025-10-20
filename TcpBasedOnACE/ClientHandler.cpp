#include "ClientHandler.h"
ClientHandler::ClientHandler():peer_(nullptr),set_call_back_sign(false)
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
	ACE_DEBUG((LM_INFO, ACE_TEXT("Received from scanner: %s\n"), buffer));
	if(set_call_back_sign)
		scanner_call_back_ptr(buffer);
	return 0;
}

ACE_HANDLE ClientHandler::get_handle() const
{
	return peer_.get_handle();
}

ssize_t ClientHandler::send_data_to_server(const char * data)
{
	// ∑¢ÀÕ≤‚ ‘œ˚œ¢
	const char* msg = data;
	return peer_.send(msg, ACE_OS::strlen(msg));
}