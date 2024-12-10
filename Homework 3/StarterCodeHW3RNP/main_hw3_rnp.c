/**
 * @file main_hw3_rnp.c
 * @brief File with main function for CS 350 Homework #3: Random Numbers Problem
 * @author Brian Powell
 * @version 3.0
 *
 * Place this file in the same directory as your own source code and add it to your project.
 *
 * DO NOT MODIFY THE CONTENTS OF THIS FILE OTHER THAN AS INDICATED BELOW.
 */
#include "hw3_rnp.h"
#include "test_hw3_rnp.h"
#include "ctest.h"
#include "unity.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <errno.h>

/**
 * @brief Program entry point
 * @return Status code
*/
int main(void)
{
	// Seed random number generator for main process
	srand((unsigned int) time(NULL));

	// Server IP
	const char* server_ip = "127.0.0.1";

	// Set server port for unit tests
	const uint16_t test_server_port = (uint16_t)((rand() % 1000) + 1000);
	printf("[INFO] Server will use port %u for unit tests.\n", test_server_port);

	// Number of clients to fork
	const unsigned int client_count = 4;

	// Number of messages per client
	const unsigned int messages_per_client = 5;

	// Number of seconds to wait between sending each message
	const unsigned int message_delay = 1;

	// Run unit tests
	run_tests(server_ip, test_server_port);

	// Print name of programmer
	printf("Code written by %s.\n", get_programmer_name());

	// Set server port for running program
	const uint16_t run_server_port = (uint16_t)((rand() % 1000) + 1000);
	printf("[INFO] Server will use port %u for running program.\n", run_server_port);

	// Fork children to serve as client senders
	fork_clients(server_ip, run_server_port, client_count, messages_per_client, message_delay);

	// Run server
	run_server(server_ip, run_server_port, client_count, messages_per_client, message_delay);

	return 0;	
}

void store_result_handle_accepted_client_connection(int return_value)
{
	// Set up shared memory
	int shm_id = shmget(RESULT_HANDLE_ACCEPTED_CLIENT_CONNECTION, sizeof(int), IPC_CREAT | 0666);
	TEST_ASSERT_NOT_EQUAL_MESSAGE(-1, shm_id, "Could not set up shared memory.");

	// Attach to shared memory
	int* sharedPtr = (int*)shmat(shm_id, NULL, 0);
	TEST_ASSERT_NOT_EQUAL_MESSAGE((void*)-1, sharedPtr, "Could not attach to shared memory.");

	// Store value in shared memory
	*sharedPtr = return_value;

	// Detach shared memory
	shmdt(sharedPtr);
	sharedPtr = NULL;

	// Store value for wait_for_client_connections return value
	store_result_wait_for_client_connections(return_value);
}

int get_result_handle_accepted_client_connection(void)
{
	// Set up shared memory
	int shm_id = shmget(RESULT_HANDLE_ACCEPTED_CLIENT_CONNECTION, sizeof(int), IPC_CREAT | 0666);
	TEST_ASSERT_NOT_EQUAL_MESSAGE(-1, shm_id, "Could not set up shared memory.");

	// Attach to shared memory
	int* sharedPtr = (int*)shmat(shm_id, NULL, 0);
	TEST_ASSERT_NOT_EQUAL_MESSAGE((void*)-1, sharedPtr, "Could not attach to shared memory.");

	// Get value from shared memory
	int return_value = *sharedPtr;

	// Detach shared memory
	shmdt(sharedPtr);
	sharedPtr = NULL;

	// Mark shared memory for deletion
	shmctl(shm_id, IPC_RMID, NULL);

	return return_value;
}

void initialize_result_wait_for_client_connections(void)
{
	// Set up shared memory
	int shm_id = shmget(RESULT_WAIT_FOR_CLIENT_CONNECTIONS, sizeof(int), IPC_CREAT | 0666);
	TEST_ASSERT_NOT_EQUAL_MESSAGE(-1, shm_id, "Could not set up shared memory.");

	// Attach to shared memory
	int* sharedPtr = (int*)shmat(shm_id, NULL, 0);
	TEST_ASSERT_NOT_EQUAL_MESSAGE((void*)-1, sharedPtr, "Could not attach to shared memory.");

	// Initialize to 0
	*sharedPtr = 0;

	// Detach shared memory
	shmdt(sharedPtr);
	sharedPtr = NULL;
}

void store_result_wait_for_client_connections(int return_value)
{
	// Set up shared memory
	int shm_id = shmget(RESULT_WAIT_FOR_CLIENT_CONNECTIONS, sizeof(int), IPC_CREAT | 0666);
	TEST_ASSERT_NOT_EQUAL_MESSAGE(-1, shm_id, "Could not set up shared memory.");

	// Attach to shared memory
	int* sharedPtr = (int*)shmat(shm_id, NULL, 0);
	TEST_ASSERT_NOT_EQUAL_MESSAGE((void*)-1, sharedPtr, "Could not attach to shared memory.");

	// Add to existing value in shared memory
	*sharedPtr += return_value;

	// Detach shared memory
	shmdt(sharedPtr);
	sharedPtr = NULL;
}

int get_result_wait_for_client_connections(void)
{
	// Set up shared memory
	int shm_id = shmget(RESULT_WAIT_FOR_CLIENT_CONNECTIONS, sizeof(int), IPC_CREAT | 0666);
	TEST_ASSERT_NOT_EQUAL_MESSAGE(-1, shm_id, "Could not set up shared memory.");

	// Attach to shared memory
	int* sharedPtr = (int*)shmat(shm_id, NULL, 0);
	TEST_ASSERT_NOT_EQUAL_MESSAGE((void*)-1, sharedPtr, "Could not attach to shared memory.");

	// Get value from shared memory
	int return_value = *sharedPtr;

	// Detach shared memory
	shmdt(sharedPtr);
	sharedPtr = NULL;

	// Mark shared memory for deletion
	shmctl(shm_id, IPC_RMID, NULL);

	return return_value;
}
