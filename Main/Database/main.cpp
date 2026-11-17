#include "DatabaseServer.hpp"
int main()
{
    std::unique_ptr<DatabaseServer> server = std::make_unique<DatabaseServer>(true, 4000, 8);
	ServerAgent* agent = new ServerAgent(std::move(server), basicResolution);
	try
	{
		if (agent == nullptr) throw "Null object";
    	if (!agent->Initialize(LOCALHOST)) throw "Initialize";
		std::cout<< " ======================== Start ======================== " << std::endl;
		agent->Run();
	}
	catch(const char* msg)
	{
		std::cout << msg << " ERROR" << std::endl;
	}
	if (agent != nullptr) delete agent;
	std::cout << " ======================== End ======================== " << std::endl;
    return 0;
}