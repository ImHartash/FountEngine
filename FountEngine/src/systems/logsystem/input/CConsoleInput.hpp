// Will be in future. I decide to add Console Vars, 
// but this is too hard and meaningless. Will be in future :D
// feature/convars

#pragma once
#include <string>
#include <thread>
#include <vector>
#include <mutex>
#include <atomic>

class CConsoleInput {
public:
	bool Initialize();

	void Start();
	void Stop();
	bool PopLine(std::string& strOutput);

private:
	std::thread m_ReaderThread;
	std::mutex m_Mutex;
	std::atomic<bool> m_bRunning = false;

	std::vector<std::string> m_vecCommandQueue;
};