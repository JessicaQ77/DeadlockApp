// Answer to question 4-a

#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;
using namespace std::chrono_literals;

mutex resourceA;
mutex resourceB;
mutex resourceC;

void thread1() {
	cout << "Thread1 - Attempting to lock resource A\n";
	lock_guard<std::mutex> lockA(resourceA);
	cout << "Thread1 - resource A acquired\n";

	// simulate work
	this_thread::sleep_for(100ms);

	cout << "Thread1 - Attempting to lock resource B\n";
	lock_guard<std::mutex> lockB(resourceB); 
	cout << "Thread1 - resource B acquired\n";
}

void thread2() {
	cout << "Thread2 - Attempting to lock resource B\n";
	lock_guard<std::mutex> lockB(resourceB);
	cout << "Thread2 - resource B acquired\n";

	// simulate work
	this_thread::sleep_for(100ms);

	cout << "Thread2 - Attempting to lock resource C\n";
	lock_guard<std::mutex> lockC(resourceC); 
	cout << "Thread2 - resource C acquired\n";
}

void thread3() {
	cout << "Thread3 - Attempting to lock resource C\n";
	lock_guard<std::mutex> lockC(resourceC);
	cout << "Thread3 - resource C acquired\n";

	// simulate work
	this_thread::sleep_for(100ms);

	cout << "Thread3 - Attempting to lock resource A\n";
	lock_guard<std::mutex> lockA(resourceA); 
	cout << "Thread3 - resource A acquired\n";
}

int main() {
	cout << "Starting threads: 1, 2, 3 ...\n";

	thread t1(thread1);
	thread t2(thread2);
	thread t3(thread3);

	// Wait for all 3 threads to finish
	t1.join();
	t2.join();
	t3.join();

	cout << "Completed: thread1, thread2, thread3 \n";
	return 0;
}

// Adding here for testing github branch purposes