#include "GameServer.hpp"


// cd ~/myserver/Main/Game/build && cmake .. && make gameserver
// ./gameserver
int main()
{
    std::unique_ptr<GameServer> server = std::make_unique<GameServer>(false, 8080, 8, true, 30);
	ServerAgent* agent = new ServerAgent(std::move(server), basicResolution);
	try
	{
		if (agent == nullptr) throw "Null object";
    	if (!agent->Initialize()) throw "Initialize";

		//std::cout<< " ======================== Start ======================== " << std::endl;

		agent->Run();
	}
	catch(const char* msg)
	{
		std::cout << msg << " ERROR" << std::endl;
	}
	if (agent != nullptr) delete agent;
	//std::cout << " ======================== End ======================== " << std::endl;
    return 0;
}