/**
 * @file test_hw3_rnp.c
 * @brief Tests source code file for CS 350 Homework #3: Random Numbers Problem
 * @author Brian Powell
 * @version 3.0
 *
 * Place this file in the same directory as your own source code and add it to your project.
 *
 * DO NOT MODIFY THE CONTENTS OF THIS FILE.
 */

 // Use GNU source for kill and usleep functions
#define _GNU_SOURCE

// Set timeout for forked processes
#define TIMEOUT_SECONDS 15

// Set timeout for select statement
#define TIMEOUT_SELECT_SECONDS 2

#include "unity.h"
#include "hw3_rnp.h"
#include "test_hw3_rnp.h"
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdbool.h>
#include "ctest.h"
#include <arpa/inet.h>

// Track original runner PID
pid_t runner_pid;

// Access Unity status
extern struct UNITY_STORAGE_T Unity;

 // Define test values
static char* testvalue_server_ip = NULL;
static unsigned short testvalue_server_port = 0;
static const pid_t testvalue_client_pid = 999;
static const int testvalue_random_number = 9999;

// Define variables to track if functions have been implemented
static bool not_implemented_get_programmer_name = false;
static bool not_implemented_generate_seed = false;
static bool not_implemented_get_socket = false;
static bool not_implemented_get_network_socket_address = false;
static bool not_implemented_generate_message = false;
static bool not_implemented_generate_multiple_messages = false;
static bool not_implemented_send_message = false;
static bool not_implemented_send_multiple_messages = false;
static bool not_implemented_run_client = false;
static bool not_implemented_fork_clients = false;
static bool not_implemented_receive_messages = false;
static bool not_implemented_accept_connection = false;
static bool not_implemented_handle_accepted_client_connection = false;
static bool not_implemented_fork_client_connection_handler = false;
static bool not_implemented_wait_for_client_connections = false;
static bool not_implemented_run_server = false;

// Define functions to track if functions crash
static bool crashes_get_programmer_name = false;
static bool crashes_generate_seed = false;
static bool crashes_get_socket = false;
static bool crashes_get_network_socket_address = false;
static bool crashes_generate_message = false;
static bool crashes_generate_multiple_messages = false;
static bool crashes_send_message = false;
static bool crashes_send_multiple_messages = false;
static bool crashes_run_client = false;
static bool crashes_fork_clients = false;
static bool crashes_receive_messages = false;
static bool crashes_accept_connection = false;
static bool crashes_handle_accepted_client_connection = false;
static bool crashes_fork_client_connection_handler = false;
static bool crashes_wait_for_client_connections = false;
static bool crashes_run_server = false;

const char* __attribute__((weak)) get_programmer_name(void)
{
	printf("get_programmer_name is not implemented\n");

	// Mark function as not implemented
	not_implemented_get_programmer_name = true;

	return UNIMPLEMENTED_RETURN_POINTER;
}

unsigned int __attribute__((weak)) generate_seed(void)
{
	printf("generate_seed is not implemented\n");

	// Mark function as not implemented
	not_implemented_generate_seed = true;

	return UNIMPLEMENTED_RETURN_UNSIGNED_INT;
}

int __attribute__((weak)) get_socket(void)
{
	printf("get_socket is not implemented\n");

	// Mark function as not implemented
	not_implemented_get_socket = true;

	return UNIMPLEMENTED_RETURN_INT;
}

struct sockaddr_in __attribute__((weak)) get_network_socket_address(const char* server_ip, uint16_t server_port)
{
	printf("build_socket_settings is not implemented\n");

	// Mark function as not implemented
	not_implemented_get_network_socket_address = true;

	// Build empty socket
	struct sockaddr_in socket_settings;
	memset(&socket_settings, 0, sizeof(struct sockaddr_in));

	return socket_settings;
}

struct message __attribute__((weak)) generate_message(void)
{
	printf("generate_message is not implemented\n");

	// Mark function as not implemented
	not_implemented_generate_message = true;

	// Build empty message
	struct message msg;
	memset(&msg, 0, sizeof(struct message));

	return msg;
}

struct message* __attribute__((weak)) generate_multiple_messages(const unsigned int message_count)
{
	printf("generate_multiple_messages is not implemented\n");

	// Mark function as not implemented
	not_implemented_generate_multiple_messages = true;

	return UNIMPLEMENTED_RETURN_POINTER;
}

ssize_t __attribute__((weak)) send_message(int socket_descriptor, struct message* message)
{
	printf("send_message is not implemented\n");

	// Mark function as not implemented
	not_implemented_send_message = true;

	return UNIMPLEMENTED_RETURN_INT;
}

ssize_t __attribute__((weak)) send_multiple_messages(int socket_descriptor, struct message* messages, const unsigned int message_count, const unsigned int message_delay)
{
	printf("send_multiple_messages is not implemented\n");

	// Mark function as not implemented
	not_implemented_send_multiple_messages = true;

	return UNIMPLEMENTED_RETURN_INT;
}

void __attribute__((weak)) run_client(const char* server_ip, const uint16_t server_port, const unsigned int message_count, const unsigned int message_delay)
{
	printf("run_client is not implemented\n");

	// Mark function as not implemented
	not_implemented_run_client = true;
}

void __attribute__((weak)) fork_clients(const char* server_ip, const uint16_t server_port, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay)
{
	printf("fork_clients is not implemented\n");

	// Mark function as not implemented
	not_implemented_fork_clients = true;
}

int __attribute__((weak)) receive_messages(int connection_descriptor)
{
	printf("receive_messages is not implemented\n");

	// Mark function as not implemented
	not_implemented_receive_messages = true;

	return UNIMPLEMENTED_RETURN_INT;
}

int __attribute__((weak)) accept_connection(int socket_descriptor)
{
	printf("accept_connection is not implemented\n");

	// Mark function as not implemented
	not_implemented_accept_connection = true;

	return UNIMPLEMENTED_RETURN_INT;
}

void __attribute__((weak)) handle_accepted_client_connection(int socket_descriptor, int connection_descriptor)
{
	printf("handle_accepted_client_connection is not implemented\n");

	// Mark function as not implemented
	not_implemented_handle_accepted_client_connection = true;
}

void __attribute__((weak)) fork_client_connection_handler(int socket_descriptor, int connection_descriptor)
{
	printf("fork_client_connection_handler is not implemented\n");

	// Mark function as not implemented
	not_implemented_fork_client_connection_handler = true;
}

void __attribute__((weak)) wait_for_client_connections(int socket_descriptor, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay)
{
	printf("wait_for_client_connections is not implemented\n");

	// Mark function as not implemented
	not_implemented_wait_for_client_connections = true;
}

/**
 * @brief Runs server for receiving messages
 * @param server_ip IPv4 address for server to listen on
 * @param server_port Port for server to listen on
 * @param client_count Number of forked clients that will send messages
 * @param message_count Number of messages that will be sent
 * @param message_delay Number of seconds to wait between sending each message
*/
int __attribute__((weak)) run_server(const char* server_ip, const uint16_t server_port, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay)
{
	printf("run_server is not implemented\n");

	// Mark function as not implemented
	not_implemented_run_server = true;

	return UNIMPLEMENTED_RETURN_INT;
}

void setUp(void)
{
	// set up test environment for each new test

}

void tearDown(void)
{
	// Determine if we are the original process
	if (Unity.CurrentTestFailed && runner_pid != getpid())
	{
		// We are not the original process. Print our PID.
		char error_message[50];
		sprintf(error_message, " [Forked PID %d]", getpid());
		UnityPrint(error_message);

		// Clean up output then exit
		UNITY_EXEC_TIME_STOP();
		UnityConcludeTest();

		// Exit
		exit(EXIT_TEST_FAILED);
	}
}

void run_tests(const char* server_ip, const uint16_t server_port)
{
	// Put test variables into file-scoped variables
	testvalue_server_ip = (char*)server_ip;
	testvalue_server_port = server_port;

	// Store PID of original process
	runner_pid = getpid();

	// Display status
	puts("");
	puts("==========");
	puts("Running tests...");
	puts("");

	// Display note about port usage
	puts("If you encounter situations where multiple tests are failing, it may be due to the port being in use.");
	puts("You should try re-running the tests to see if the issue resolves itself when a new port is randomly chosen on a new test run.");
	puts("");

	// Run tests
	UNITY_BEGIN();

	puts("Step 2c: Running get_programmer_name test...");
	RUN_TEST(test_2c_get_programmer_name);
	puts("");

	puts("Step 2d: Running generate_seed test...");
	puts("These tests are relatively slow. Please be patient.");
	RUN_TEST(test_2d_generate_seed_single_process);
	RUN_TEST(test_2d_generate_seed_multiple_processes);
	puts("");

	puts("Step 2e: Running get_socket test...");
	RUN_TEST(test_2e_get_socket);
	puts("");

	puts("Step 2f: Running build_socket_settings test...");
	RUN_TEST(test_2f_get_network_socket_address);
	puts("");

	puts("Step 2g: Running generate_message test...");
	RUN_TEST(test_2g_generate_message);
	puts("");

	puts("Step 2h: Running generate_multiple_messages test...");
	RUN_TEST(test_2h_generate_multiple_messages);
	puts("");

	puts("Step 2i: Running send_message test...");
	RUN_TEST(test_2i_send_message);
	puts("");

	puts("Step 2j: Running send_multiple_messages test...");
	puts("This test cannot check if you are sleeping for the specified number of seconds between messages. You must check this yourself.");
	RUN_TEST(test_2j_send_multiple_messages);
	puts("");

	puts("Step 2k: Running run_client test...");
	puts("This test cannot check if you are seeding the random number generator. You must check this yourself.");
	RUN_TEST(test_2k_run_client);
	puts("");

	puts("Step 2l: Running fork_clients test...");
	RUN_TEST(test_2l_fork_clients);
	puts("");

	puts("Step 2m: Running receive_messages test...");
	RUN_TEST(test_2m_receive_messages);
	puts("");

	puts("Step 2n: Running accept_connection test...");
	RUN_TEST(test_2n_accept_connection);
	puts("");

	puts("Step 2o: Running handle_accepted_client_connection test...");
	RUN_TEST(test_2o_handle_accepted_client_connection);
	puts("");

	puts("Step 2p: Running fork_client_connection_handler test...");
	RUN_TEST(test_2p_fork_client_connection_handler_valid_connection);
	RUN_TEST(test_2p_fork_client_connection_handler_invalid_connection);
	puts("");

	puts("Step 2q: Running wait_for_client_connections test...");
	RUN_TEST(test_2q_wait_for_client_connections);
	puts("");

	puts("Step 2r: Running run_server test...");
	RUN_TEST(test_2r_run_server);
	puts("");

	UNITY_END();

	// Display message about evaluating with different unit tests 
	puts("");
	puts("Your instructor may evaluate your program with different unit tests than were provided to you.");

	// Display blank lines
	puts("");
	puts("==========");
	puts("");
}

void test_2c_get_programmer_name(void)
{
	// Use helper function to get programmer name
	const char* actual = helper_get_programmer_name();

	// Check that the string is not NULL
	TEST_ASSERT_NOT_NULL_MESSAGE(actual, "The get_programmer_name function returned NULL.");

	// Check that the string is not empty
	TEST_ASSERT_NOT_EMPTY_MESSAGE(actual, "The programmer name is empty.");
}

void test_2d_generate_seed_single_process(void)
{
	// Number of seeds to generate
	unsigned int num_seeds = 5;

	// Create array to store seeds
	unsigned int seeds[num_seeds];
	memset(seeds, 0, num_seeds * sizeof(unsigned int));

	// Generate seeds
	for (unsigned int i = 0; i < num_seeds; i++)
	{
		seeds[i] = helper_generate_seed();

		// If not the last seed, wait a second before next seed to check for time-based uniqueness
		if (i < num_seeds - 1)
		{
			sleep(1);
		}
	}

	// Check each seed for uniqueness
	for (unsigned int i = 0; i < num_seeds; i++)
	{
		// Check to ensure seed is greater than zero
		TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, seeds[i], "Generated seed cannot be less than 0.");

		for (unsigned int j = i + 1; j < num_seeds; j++)
		{
			TEST_ASSERT_NOT_EQUAL_MESSAGE(seeds[i], seeds[j], "Duplicate seed values were generated.");
		}
	}
}

void test_2d_generate_seed_multiple_processes(void)
{
	// Number of children to fork
	unsigned int num_children = 5;

	// Buffer for error messages
	char error_message[500];

	// Create the shared memory segment
	int shmid = shmget((key_t)rand(), num_children * sizeof(unsigned int), IPC_CREAT | 0666);
	sprintf(error_message, "[PID %d] Failed to create shared memory segment.", getpid());
	TEST_ASSERT_NOT_EQUAL_MESSAGE(-1, shmid, error_message);

	// Attach the shared memory segment
	unsigned int* seed_valuesPtr = shmat(shmid, NULL, 0);
	sprintf(error_message, "[PID %d] Failed to attach shared memory segment.", getpid());
	TEST_ASSERT_NOT_EQUAL_MESSAGE((unsigned int*)-1, seed_valuesPtr, error_message);

	// Initialize shared memory to 0
	memset(seed_valuesPtr, 0, num_children * sizeof(int));

	// Fork multiple children to test for unique seeds
	pid_t child_pids[num_children];
	for (int child_num = 0; child_num < 5; child_num++) {
		// Fork child
		child_pids[child_num] = fork();
		if (child_pids[child_num] < 0) {
			// Fork failed

			// Generate error message			
			sprintf(error_message, "[PID %d] Fork failed for child %d: %s", getpid(), child_num, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Have child run generate_seed()
		if (child_pids[child_num] == 0) {
			// Run number generator
			unsigned int seed = helper_generate_seed();

			// Store seed in shared memory
			seed_valuesPtr[child_num] = seed;

			// Detach the shared memory segment
			int shmdt_return = shmdt(seed_valuesPtr);
			if (shmdt_return == -1)
			{
				printf("[PID %d] Failed to detach shared memory segment.\n", getpid());

				exit(EXIT_SHM_FAILED);
			}

			exit(0);
		}
	}

	// Parent process waits for all children to finish
	for (int i = 0; i < num_children; i++) {
		WAIT_FOR_CHILD_PID(child_pids[i], generate_seed);
	}

	// Check each seed for uniqueness
	for (int i = 0; i < num_children; i++)
	{
		// Check to ensure seed is greater than zero
		TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, seed_valuesPtr[i], "Generated seed cannot be less than 0.");

		for (int j = i + 1; j < num_children; j++)
		{
			TEST_ASSERT_NOT_EQUAL_MESSAGE(seed_valuesPtr[i], seed_valuesPtr[j], "Duplicate seed values were generated across processes.");
		}
	}

	// Detach the shared memory segment
	int shmdt_return = shmdt(seed_valuesPtr);
	sprintf(error_message, "[PID %d] Failed to detach shared memory segment.", getpid());
	TEST_ASSERT_NOT_EQUAL_MESSAGE(-1, shmdt_return, error_message);

	// Remove the shared memory segment
	int shmctl_return = shmctl(shmid, IPC_RMID, NULL);
	sprintf(error_message, "[PID %d] Failed to remove shared memory segment.", getpid());
	TEST_ASSERT_NOT_EQUAL_MESSAGE(-1, shmctl_return, error_message);
}

void test_2e_get_socket(void)
{
	// Buffer for error messages
	char error_message[500];

	// Get socket
	int socket_descriptor = helper_get_socket();

	// Tests are in helper_get_socket function

	// Close socket
	int close_socket_return = close(socket_descriptor);
	if (close_socket_return == -1)
	{
		sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
		TEST_FAIL_MESSAGE(error_message);
	}
}

void test_2f_get_network_socket_address(void)
{
	// Build socket settings using user code
	struct sockaddr_in actual_settings = helper_get_network_socket_address(testvalue_server_ip, testvalue_server_port);

	// Get socket address
	struct sockaddr_in* expected_settings = testsupport_create_network_socket_address();

	// Check socket settings
	TEST_ASSERT_EQUAL_MESSAGE(expected_settings->sin_family, actual_settings.sin_family, "The build_socket_settings function set the sin_family wrong.");
	TEST_ASSERT_EQUAL_MESSAGE(expected_settings->sin_port, actual_settings.sin_port, "The build_socket_settings function set the sin_port wrong.");
	TEST_ASSERT_EQUAL_MESSAGE(expected_settings->sin_addr.s_addr, actual_settings.sin_addr.s_addr, "The build_socket_settings function set the ssin_addr wrong.");

	// Free memory
	free(expected_settings);
	expected_settings = NULL;
}

void test_2g_generate_message(void)
{
	// Generate message
	helper_generate_message();

	// Tests are in helper_generate_message function
}

void test_2h_generate_multiple_messages(void)
{
	// Generate messages
	unsigned int message_count = 5;
	struct message* messages = helper_generate_multiple_messages(message_count);

	// Tests are in helper_generate_multiple_messages function

	// Free memory
	free(messages);
	messages = NULL;
}

void test_2i_send_message(void)
{
	// Generate message
	struct message expected_msg = testsupport_create_test_message();

	// Buffer for error messages
	char error_message[500];

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Get socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Connect to server
		int connect_return = connect(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (connect_return == -1)
		{
			// Generate error message
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));

			// Close socket
			close(socket_descriptor);

			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(socket_settings);
		socket_settings = NULL;

		// Send message
		ssize_t send_return = helper_send_message(socket_descriptor, &expected_msg);
		if (send_return == -1)
		{
			// Generate error message
			sprintf(error_message, "[PID %d] Could not send message: %s.", getpid(), strerror(errno));

			// Close socket
			close(socket_descriptor);

			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Get a socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Bind to socket
		int bind_return = bind(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (bind_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not bind to socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory from socket settings
		free(socket_settings);
		socket_settings = NULL;

		// Listen for connections
		int listen_return = listen(socket_descriptor, 1);
		if (listen_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not listen on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Get items for select
		fd_set select_descriptors = testsupport_build_fd_set(socket_descriptor);
		struct timeval select_timeval = testsupport_build_timeval(TIMEOUT_SELECT_SECONDS);

		// Use select to handle timeout, looping in case of EINTR signal interruption
		int select_result;
		do {
			select_result = select(socket_descriptor + 1, &select_descriptors, (fd_set*)0, (fd_set*)0, &select_timeval);
		} while (select_result == -1 && errno == EINTR);

		// See if select had error or timed out
		if (select_result < 0)
		{
			// Select encountered error
			sprintf(error_message, "Error waiting for connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}
		else if (select_result == 0)
		{
			// Select timed out
			sprintf(error_message, "Server timed out waiting for a connection on socket ID #%d-%d.", getpid(), socket_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Accept connection
		int connection_descriptor = accept(socket_descriptor, NULL, NULL);
		if (connection_descriptor == -1)
		{
			sprintf(error_message, "Could not accept connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Receive messages
		int received_count = 0;
		struct message received_msg = { 0, 0 };
		ssize_t receive_return; // Number of bytes read
		while ((receive_return = (int) TEMP_FAILURE_RETRY(read(connection_descriptor, &received_msg, sizeof(struct message)))) != 0)
		{
			// Check for error
			if (receive_return < 0)
			{
				// Generate error message
				sprintf(error_message, "Could not receive message on connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

				// Close connection
				close(connection_descriptor);

				// Close socket
				close(socket_descriptor);

				TEST_FAIL_MESSAGE(error_message);
			}
			else
			{
				// Check to make sure we haven't received too many messages
				if (received_count >= 1)
				{
					// Close connection
					close(connection_descriptor);

					// Close socket
					close(socket_descriptor);

					TEST_FAIL_MESSAGE("Received more messages than expected.");
				}

				// Check message contents
				if (expected_msg.client_pid != received_msg.client_pid)
				{
					// Generate error message
					sprintf(error_message, "The client PID was not properly sent. Expected: %d. Actual: %d.", expected_msg.client_pid, received_msg.client_pid);

					// Close connection
					close(connection_descriptor);

					// Close socket
					close(socket_descriptor);

					TEST_FAIL_MESSAGE(error_message);
				}
				if (expected_msg.random_number != received_msg.random_number)
				{
					// Generate error message
					sprintf(error_message, "The random number was not properly sent. Expected: %d. Actual: %d.", expected_msg.random_number, received_msg.random_number);

					// Close connection
					close(connection_descriptor);

					// Close socket
					close(socket_descriptor);

					TEST_FAIL_MESSAGE(error_message);
				}

				// Increment count of received messages
				received_count++;
			}
		}

		// Check for error with receiving messages
		if (receive_return == -1)
		{
			// Build error message
			sprintf(error_message, "Could not receive message on connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close connection
		int close_connection_return = close(connection_descriptor);
		if (close_connection_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not close connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for child process to finish
		WAIT_FOR_CHILD_PID(child_pid, send_message);

		// Check message contents
		TEST_ASSERT_EQUAL_MESSAGE(expected_msg.client_pid, received_msg.client_pid, "The client PID was not properly sent.");
		TEST_ASSERT_EQUAL_MESSAGE(expected_msg.random_number, received_msg.random_number, "The random number was not properly sent.");
	}
}

void test_2j_send_multiple_messages(void)
{
	// Number of messages to be generated
	unsigned int message_count = (unsigned int)(rand() % 5 + 2);

	// Buffer for error messages
	char error_message[500];

	// Generate message
	struct message* expected_messages = testsupport_create_test_messages(message_count);

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Get socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Connect to server
		int connect_return = connect(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (connect_return == -1)
		{
			// Generate error message
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));

			// Close socket
			close(socket_descriptor);

			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(socket_settings);
		socket_settings = NULL;

		// Send messages
		ssize_t send_multiple_messages_return = helper_send_multiple_messages(socket_descriptor, expected_messages, message_count, 0);
		if (send_multiple_messages_return != message_count * sizeof(struct message))
		{
			// Generate error message
			sprintf(error_message, "Did not send the expected number of messages. Expected: %u. Actual: %zd.", message_count, send_multiple_messages_return);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(expected_messages);
		expected_messages = NULL;

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Get a socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Bind to socket
		int bind_return = bind(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (bind_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not bind to socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory from socket settings
		free(socket_settings);
		socket_settings = NULL;

		// Listen for connections
		int listen_return = listen(socket_descriptor, 1);
		if (listen_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not listen on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Get items for select
		fd_set select_descriptors = testsupport_build_fd_set(socket_descriptor);
		struct timeval select_timeval = testsupport_build_timeval(TIMEOUT_SELECT_SECONDS);

		// Use select to handle timeout, looping in case of EINTR signal interruption
		int select_result;
		do {
			select_result = select(socket_descriptor + 1, &select_descriptors, (fd_set*)0, (fd_set*)0, &select_timeval);
		} while (select_result == -1 && errno == EINTR);

		// See if select had error or timed out
		if (select_result < 0)
		{
			// Select encountered error
			sprintf(error_message, "Error waiting for connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}
		else if (select_result == 0)
		{
			// Select timed out
			sprintf(error_message, "Server timed out waiting for a connection on socket ID #%d-%d.", getpid(), socket_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Accept connection
		int connection_descriptor = accept(socket_descriptor, NULL, NULL);
		if (connection_descriptor == -1)
		{
			sprintf(error_message, "Could not accept connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Receive messages
		int received_count = 0;
		struct message received_msg = { 0, 0 };
		ssize_t receive_return; // Number of bytes read
		while ((receive_return = (int) TEMP_FAILURE_RETRY(read(connection_descriptor, &received_msg, sizeof(struct message)))) != 0)
		{
			// Check for error
			if (receive_return < 0)
			{
				// Generate error message
				sprintf(error_message, "Could not receive message on connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

				// Close connection
				close(connection_descriptor);

				// Close socket
				close(socket_descriptor);

				TEST_FAIL_MESSAGE(error_message);
			}
			else
			{
				// Check to make sure we haven't received too many messages
				if (received_count >= message_count)
				{
					// Close connection
					close(connection_descriptor);

					// Close socket
					close(socket_descriptor);

					TEST_FAIL_MESSAGE("Received more messages than expected.");
				}

				// Check message contents
				if (expected_messages[received_count].client_pid != received_msg.client_pid)
				{
					// Generate error message
					sprintf(error_message, "The client PID was not properly sent for message #%d. Expected: %d. Actual: %d.", received_count + 1, expected_messages[received_count].client_pid, received_msg.client_pid);

					// Close connection
					close(connection_descriptor);

					// Close socket
					close(socket_descriptor);

					TEST_FAIL_MESSAGE(error_message);
				}
				if (expected_messages[received_count].random_number != received_msg.random_number)
				{
					// Generate error message
					sprintf(error_message, "The random number was not properly sent for message #%d. Expected: %d. Actual: %d.", received_count + 1, expected_messages[received_count].random_number, received_msg.random_number);

					// Close connection
					close(connection_descriptor);

					// Close socket
					close(socket_descriptor);

					TEST_FAIL_MESSAGE(error_message);
				}

				// Increment count of received messages
				received_count++;
			}
		}

		// Check for error with receiving messages
		if (receive_return == -1)
		{
			// Build error message
			sprintf(error_message, "Could not receive message on connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close connection
		int close_connection_return = close(connection_descriptor);
		if (close_connection_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not close connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for child process to finish
		WAIT_FOR_CHILD_PID(child_pid, send_multiple_messages);

		// Free memory
		free(expected_messages);
		expected_messages = NULL;
	}
}

void test_2k_run_client(void)
{
	// Number of messages to be generated
	unsigned int message_count = (unsigned int)(rand() % 5 + 2);

	// Buffer for error messages
	char error_message[500];

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Run client
		helper_run_client(testvalue_server_ip, testvalue_server_port, message_count, 0);

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Get a socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Bind to socket
		int bind_return = bind(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (bind_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not bind to socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory from socket settings
		free(socket_settings);
		socket_settings = NULL;

		// Listen for connections
		int listen_return = listen(socket_descriptor, 1);
		if (listen_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not listen on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Get items for select
		fd_set select_descriptors = testsupport_build_fd_set(socket_descriptor);
		struct timeval select_timeval = testsupport_build_timeval(TIMEOUT_SELECT_SECONDS);

		// Use select to handle timeout, looping in case of EINTR signal interruption
		int select_result;
		do {
			select_result = select(socket_descriptor + 1, &select_descriptors, (fd_set*)0, (fd_set*)0, &select_timeval);
		} while (select_result == -1 && errno == EINTR);

		// See if select had error or timed out
		if (select_result < 0)
		{
			// Select encountered error
			sprintf(error_message, "Error waiting for connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}
		else if (select_result == 0)
		{
			// Select timed out
			sprintf(error_message, "Server timed out waiting for a connection on socket ID #%d-%d.", getpid(), socket_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

        // Accept connection
        int connection_descriptor = accept(socket_descriptor, NULL, NULL);
        if (connection_descriptor == -1)
        {
            sprintf(error_message, "Could not accept connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
                
            // Close socket
            close(socket_descriptor);
                
            TEST_FAIL_MESSAGE(error_message);
        }

		// Receive messages
		int received_count = 0;
		struct message received_messages[message_count];
		memset(received_messages, 0, message_count * sizeof(struct message));
		ssize_t receive_return; // Number of bytes read
		while ((receive_return = (int) TEMP_FAILURE_RETRY(read(connection_descriptor, &received_messages[received_count], sizeof(struct message)))) != 0)
		{
			// Check for error
			if (receive_return < 0)
			{
				// Generate error message
				sprintf(error_message, "Could not receive message on connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

				// Close connection
				close(connection_descriptor);

				// Close socket
				close(socket_descriptor);

				TEST_FAIL_MESSAGE(error_message);
			}
			else
			{
				// Check to make sure we haven't received too many messages
				if (received_count >= message_count)
				{
					// Close connection
					close(connection_descriptor);

					// Close socket
					close(socket_descriptor);

					TEST_FAIL_MESSAGE("Received more messages than expected.");
				}

				// Check message contents
				if (received_messages[received_count].client_pid <= 0)
				{
					// Generate error message
					sprintf(error_message, "The client PID was not properly sent for message #%d.", received_count + 1);

					// Close connection
					close(connection_descriptor);

					// Close socket
					close(socket_descriptor);

					TEST_FAIL_MESSAGE(error_message);
				}
				if (!(received_messages[received_count].random_number >= 0 && received_messages[received_count].random_number <= RAND_MAX))
				{
					// Generate error message
					sprintf(error_message, "The random number was not properly sent for message #%d.", received_count + 1);

					// Close connection
					close(connection_descriptor);

					// Close socket
					close(socket_descriptor);

					TEST_FAIL_MESSAGE(error_message);
				}

				// Increment count of received messages
				received_count++;
			}
		}

		// Check for error with receiving messages
		if (receive_return == -1)
		{
			// Build error message
			sprintf(error_message, "Could not receive message on connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}


		// Check all client PIDs were identical
		for (unsigned int i = 0; i < message_count; i++)
		{
			TEST_ASSERT_EQUAL_MESSAGE(received_messages[0].client_pid, received_messages[i].client_pid, "Client PIDs were not identical.");
		}

		// Check for duplicate messages
		for (unsigned int i = 0; i < message_count; i++)
		{
			for (unsigned int j = i + 1; j < message_count; j++)
			{
				TEST_ASSERT_NOT_EQUAL_MESSAGE(received_messages[i].random_number, received_messages[j].random_number, "There were duplicate random_number values across messages.");
			}
		}

		// Close connection
		int close_connection_return = close(connection_descriptor);
		if (close_connection_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not close connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for child process to finish
		WAIT_FOR_CHILD_PID(child_pid, run_client);
	}
}

void test_2l_fork_clients(void)
{
	// Buffer for error messages
	char error_message[500];

	// Number of messages to be generated
	unsigned int message_count = (unsigned int)(rand() % 5 + 2);

	// Number of clients to fork
	unsigned int client_count = (unsigned int)(rand() % 5 + 2);

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Fork clients
		helper_fork_clients(testvalue_server_ip, testvalue_server_port, client_count, message_count, 0);

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Get a socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Bind to socket
		int bind_return = bind(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (bind_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not bind to socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory from socket settings
		free(socket_settings);
		socket_settings = NULL;

		// Listen for connections
		int listen_return = listen(socket_descriptor, (int)client_count);
		if (listen_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not listen on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Define space for storing received messages
		struct message received_messages[client_count][message_count];
		memset(received_messages, 0, client_count * message_count * sizeof(struct message));

		// Accept connections for each client
		for (unsigned int client_number = 0; client_number < client_count; client_number++)
		{
			// Get items for select
			fd_set select_descriptors = testsupport_build_fd_set(socket_descriptor);
			struct timeval select_timeval = testsupport_build_timeval(TIMEOUT_SELECT_SECONDS);

			// Use select to handle timeout, looping in case of EINTR signal interruption
			int select_result;
			do {
				select_result = select(socket_descriptor + 1, &select_descriptors, (fd_set*)0, (fd_set*)0, &select_timeval);
			} while (select_result == -1 && errno == EINTR);

			// See if select had error or timed out
			if (select_result < 0)
			{
				// Select encountered error
				sprintf(error_message, "Error waiting for connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

				// Close socket
				close(socket_descriptor);

				TEST_FAIL_MESSAGE(error_message);
			}
			else if (select_result == 0)
			{
				// Select timed out
				sprintf(error_message, "Server timed out waiting for a connection on socket ID #%d-%d.", getpid(), socket_descriptor);

				// Close socket
				close(socket_descriptor);

				TEST_FAIL_MESSAGE(error_message);
			}

			// Accept connection
			int connection_descriptor = accept(socket_descriptor, NULL, NULL);
			if (connection_descriptor == -1)
			{
				sprintf(error_message, "Could not accept connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

				// Close socket
				close(socket_descriptor);

				TEST_FAIL_MESSAGE(error_message);
			}

			// Receive messages
			int received_count = 0;
			ssize_t receive_return; // Number of bytes read
			while ((receive_return = (int) TEMP_FAILURE_RETRY(read(connection_descriptor, &received_messages[client_number][received_count], sizeof(struct message)))) != 0)
			{
				// Check for error
				if (receive_return < 0)
				{
					// Generate error message
					sprintf(error_message, "Could not receive message on connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

					// Close connection
					close(connection_descriptor);

					// Close socket
					close(socket_descriptor);

					TEST_FAIL_MESSAGE(error_message);
				}
				else
				{
					// Check to make sure we haven't received too many messages
					if (received_count >= message_count)
					{
						// Close connection
						close(connection_descriptor);

						// Close socket
						close(socket_descriptor);

						TEST_FAIL_MESSAGE("Received more messages than expected.");
					}

					// Check message contents
					if (received_messages[client_number][received_count].client_pid <= 0)
					{
						// Generate error message
						sprintf(error_message, "The client PID was not properly sent for message #%d.", received_count + 1);

						// Close connection
						close(connection_descriptor);

						// Close socket
						close(socket_descriptor);

						TEST_FAIL_MESSAGE(error_message);
					}
					if (!(received_messages[client_number][received_count].random_number >= 0 && received_messages[client_number][received_count].random_number <= RAND_MAX))
					{
						// Generate error message
						sprintf(error_message, "The random number was not properly sent for message #%d.", received_count + 1);

						// Close connection
						close(connection_descriptor);

						// Close socket
						close(socket_descriptor);

						TEST_FAIL_MESSAGE(error_message);
					}

					// Increment count of received messages
					received_count++;
				}
			}

			// Check for error with receiving messages
			if (receive_return == -1)
			{
				// Build error message
				sprintf(error_message, "Could not receive message on connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

				// Close connection
				close(connection_descriptor);

				// Close socket
				close(socket_descriptor);

				TEST_FAIL_MESSAGE(error_message);
			}

			// Close connection
			int close_connection_return = close(connection_descriptor);
			if (close_connection_return == -1)
			{
				// Generate error message
				sprintf(error_message, "Could not close connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

				// Close socket
				close(socket_descriptor);

				TEST_FAIL_MESSAGE(error_message);
			}

			// Check all client PIDs were identical
			for (unsigned int i = 0; i < message_count; i++)
			{
				TEST_ASSERT_EQUAL_MESSAGE(received_messages[client_number][0].client_pid, received_messages[client_number][i].client_pid, "Client PIDs were not identical.");
			}
		}

		// Arrange random numbers into one array to check for duplicate values
		int random_numbers[client_count * message_count];
		memset(random_numbers, 0, client_count * message_count * sizeof(int));
		for (unsigned int client_number = 0; client_number < client_count; client_number++)
		{
			for (unsigned int message_number = 0; message_number < message_count; message_number++)
			{
				random_numbers[(client_number * message_count) + message_number] = received_messages[client_number][message_number].random_number;
			}
		}

		// Check for duplicate messages
		for (unsigned int i = 0; i < message_count * client_count; i++)
		{
			for (unsigned int j = i + 1; j < message_count * client_count; j++)
			{
				TEST_ASSERT_NOT_EQUAL_MESSAGE(random_numbers[i], random_numbers[j], "There were duplicate random_number values across messages.");
			}
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for child process to finish
		WAIT_FOR_CHILD_PID(child_pid, fork_clients);
	}
}

void test_2m_receive_messages(void)
{
	// Buffer for error messages
	char error_message[500];

	// Number of messages to be generated
	unsigned int message_count = (unsigned int)(rand() % 5 + 2);

	// Generate message
	struct message* messages = testsupport_create_test_messages(message_count);

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Get socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Connect to server
		int connect_return = connect(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (connect_return == -1)
		{
			// Generate error message
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));

			// Close socket
			close(socket_descriptor);
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(socket_settings);
		socket_settings = NULL;

		// Loop to send mesages
		for (unsigned int i = 0; i < message_count; i++)
		{
			// Send message to server
			ssize_t bytes_sent = write(socket_descriptor, &messages[i], sizeof(struct message));
			if (bytes_sent == -1)
			{
				// Generate error message
				sprintf(error_message, "[PID %d] Could not send message: %s.", getpid(), strerror(errno));

				// Close socket
				close(socket_descriptor);
				
				TEST_FAIL_MESSAGE(error_message);
			}
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(messages);
		messages = NULL;

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Get a socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Bind to socket
		int bind_return = bind(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (bind_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not bind to socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory from socket settings
		free(socket_settings);
		socket_settings = NULL;

		// Listen for connections
		int listen_return = listen(socket_descriptor, 1);
		if (listen_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not listen on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Get items for select
		fd_set select_descriptors = testsupport_build_fd_set(socket_descriptor);
		struct timeval select_timeval = testsupport_build_timeval(TIMEOUT_SELECT_SECONDS);

		// Use select to handle timeout, looping in case of EINTR signal interruption
		int select_result;
		do {
			select_result = select(socket_descriptor + 1, &select_descriptors, (fd_set*)0, (fd_set*)0, &select_timeval);
		} while (select_result == -1 && errno == EINTR);

		// See if select had error or timed out
		if (select_result < 0)
		{
			// Select encountered error
			sprintf(error_message, "Error waiting for connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}
		else if (select_result == 0)
		{
			// Select timed out
			sprintf(error_message, "Server timed out waiting for a connection on socket ID #%d-%d.", getpid(), socket_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Accept connection
		int connection_descriptor = accept(socket_descriptor, NULL, NULL);
		if (connection_descriptor == -1)
		{
			sprintf(error_message, "Could not accept connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Receive messages
		int received_count;
		TEST_SAVE_ABORT_FRAME();
		if (TEST_PROTECT())
		{
			received_count = helper_receive_messages(connection_descriptor);
		}
		else
		{
			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			// Reset original jump
			TEST_RESTORE_ABORT_FRAME();
		}

		// Ensure correct number of messages was received
		if (received_count != message_count)
		{
			// Generate error message
			sprintf(error_message, "The number of messages received was not correct. Expected: %d. Actual: %d.", message_count, received_count);

			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close connection
		int close_connection_return = close(connection_descriptor);
		if (close_connection_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not close connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for child process to finish
		WAIT_FOR_CHILD_PID(child_pid, receive_messages);

		// Free memory
		free(messages);
		messages = NULL;
	}
}

void test_2n_accept_connection(void)
{
	// Buffer for error messages
	char error_message[500];

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Get socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Connect to server
		int connect_return = connect(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (connect_return == -1)
		{
			// Generate error message
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));

			// Close socket
			close(socket_descriptor);

			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(socket_settings);
		socket_settings = NULL;

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Get a socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Bind to socket
		int bind_return = bind(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (bind_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not bind to socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory from socket settings
		free(socket_settings);
		socket_settings = NULL;

		// Listen for connections
		int listen_return = listen(socket_descriptor, 1);
		if (listen_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not listen on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Get items for select
		fd_set select_descriptors = testsupport_build_fd_set(socket_descriptor);
		struct timeval select_timeval = testsupport_build_timeval(TIMEOUT_SELECT_SECONDS);

		// Use select to handle timeout, looping in case of EINTR signal interruption
		int select_result;
		do {
			select_result = select(socket_descriptor + 1, &select_descriptors, (fd_set*)0, (fd_set*)0, &select_timeval);
		} while (select_result == -1 && errno == EINTR);

		// See if select had error or timed out
		if (select_result < 0)
		{
			// Select encountered error
			sprintf(error_message, "Error waiting for connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}
		else if (select_result == 0)
		{
			// Select timed out
			sprintf(error_message, "Server timed out waiting for a connection on socket ID #%d-%d.", getpid(), socket_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Accept connection
		int connection_descriptor = -1;
		TEST_SAVE_ABORT_FRAME();
		if (TEST_PROTECT())
		{
			connection_descriptor = helper_accept_connection(socket_descriptor);
		}
		else
		{
			// Close socket
			close(socket_descriptor);

			// Reset original jump
			TEST_RESTORE_ABORT_FRAME();
		}

		// Validate connection descriptor
		if (connection_descriptor == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not accept connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Do not attempt to close connection as it was already closed when the child process ended

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for child process to finish
		WAIT_FOR_CHILD_PID(child_pid, accept_connection);
	}
}

void test_2o_handle_accepted_client_connection(void)
{
	// Buffer for error messages
	char error_message[500];

	// Number of messages to be generated
	unsigned int message_count = (unsigned int)(rand() % 5 + 2);

	// Generate message
	struct message* messages = testsupport_create_test_messages(message_count);

	// Initalize shared memory to -999
	store_result_handle_accepted_client_connection(-999);

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Get socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Connect to server
		int connect_return = connect(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (connect_return == -1)
		{
			// Generate error message
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));

			// Close socket
			close(socket_descriptor);

			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(socket_settings);
		socket_settings = NULL;

		// Loop to send mesages
		for (unsigned int i = 0; i < message_count; i++)
		{
			// Send message to server
			ssize_t bytes_sent = write(socket_descriptor, &messages[i], sizeof(struct message));
			if (bytes_sent == -1)
			{
				// Generate error message
				sprintf(error_message, "[PID %d] Could not send message: %s.", getpid(), strerror(errno));

				// Close socket
				close(socket_descriptor);

				
				TEST_FAIL_MESSAGE(error_message);
			}
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(messages);
		messages = NULL;

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Get a socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Bind to socket
		int bind_return = bind(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (bind_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not bind to socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory from socket settings
		free(socket_settings);
		socket_settings = NULL;

		// Listen for connections
		int listen_return = listen(socket_descriptor, 1);
		if (listen_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not listen on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Get items for select
		fd_set select_descriptors = testsupport_build_fd_set(socket_descriptor);
		struct timeval select_timeval = testsupport_build_timeval(TIMEOUT_SELECT_SECONDS);

		// Use select to handle timeout, looping in case of EINTR signal interruption
		int select_result;
		do {
			select_result = select(socket_descriptor + 1, &select_descriptors, (fd_set*)0, (fd_set*)0, &select_timeval);
		} while (select_result == -1 && errno == EINTR);

		// See if select had error or timed out
		if (select_result < 0)
		{
			// Select encountered error
			sprintf(error_message, "Error waiting for connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}
		else if (select_result == 0)
		{
			// Select timed out
			sprintf(error_message, "Server timed out waiting for a connection on socket ID #%d-%d.", getpid(), socket_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Accept connection
		int connection_descriptor = accept(socket_descriptor, NULL, NULL);
		if (connection_descriptor == -1)
		{
			sprintf(error_message, "Could not accept connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Handle accepted client connection
		TEST_SAVE_ABORT_FRAME();
		if (TEST_PROTECT())
		{
			helper_handle_accepted_client_connection(socket_descriptor, connection_descriptor);
		}
		else
		{
			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			// Reset original jump
			TEST_RESTORE_ABORT_FRAME();
		}

		// Get return value from handle_accepted_client_connection method
		int result = get_result_handle_accepted_client_connection();
		if (message_count != result)
		{
			// Generate error message
			sprintf(error_message, "The number of messages received was not correct. Expected: %d. Actual: %d.", message_count, result);

			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close connection
		int close_connection_return = close(connection_descriptor);
		if (close_connection_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not close connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for child process to handle connection
		WAIT_FOR_CHILD_PID(child_pid, handle_accepted_client_connection);

		// Free memory
		free(messages);
		messages = NULL;
	}
}

void test_2p_fork_client_connection_handler_valid_connection(void)
{
	// Buffer for error messages
	char error_message[500];

	// Number of messages to be generated
	unsigned int message_count = (unsigned int)(rand() % 5 + 2);

	// Generate message
	struct message* messages = testsupport_create_test_messages(message_count);

	// Initalize shared memory to -999
	store_result_handle_accepted_client_connection(-999);

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Get socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Connect to server
		int connect_return = connect(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (connect_return == -1)
		{
			// Generate error message
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));

			// Close socket
			close(socket_descriptor);

			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(socket_settings);
		socket_settings = NULL;

		// Loop to send mesages
		for (unsigned int i = 0; i < message_count; i++)
		{
			// Send message to server
			ssize_t bytes_sent = write(socket_descriptor, &messages[i], sizeof(struct message));
			if (bytes_sent == -1)
			{
				// Generate error message
				sprintf(error_message, "[PID %d] Could not send message: %s.", getpid(), strerror(errno));

				// Close socket
				close(socket_descriptor);

				
				TEST_FAIL_MESSAGE(error_message);
			}
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(messages);
		messages = NULL;

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Get a socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Bind to socket
		int bind_return = bind(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (bind_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not bind to socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory from socket settings
		free(socket_settings);
		socket_settings = NULL;

		// Listen for connections
		int listen_return = listen(socket_descriptor, 1);
		if (listen_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not listen on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Get items for select
		fd_set select_descriptors = testsupport_build_fd_set(socket_descriptor);
		struct timeval select_timeval = testsupport_build_timeval(TIMEOUT_SELECT_SECONDS);

		// Use select to handle timeout, looping in case of EINTR signal interruption
		int select_result;
		do {
			select_result = select(socket_descriptor + 1, &select_descriptors, (fd_set*)0, (fd_set*)0, &select_timeval);
		} while (select_result == -1 && errno == EINTR);

		// See if select had error or timed out
		if (select_result < 0)
		{
			// Select encountered error
			sprintf(error_message, "Error waiting for connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}
		else if (select_result == 0)
		{
			// Select timed out
			sprintf(error_message, "Server timed out waiting for a connection on socket ID #%d-%d.", getpid(), socket_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Accept connection
		int connection_descriptor = accept(socket_descriptor, NULL, NULL);
		if (connection_descriptor == -1)
		{
			sprintf(error_message, "Could not accept connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Fork client connection handler with a valid connection descriptor
		TEST_SAVE_ABORT_FRAME();
		if (TEST_PROTECT())
		{
			helper_fork_client_connection_handler(socket_descriptor, connection_descriptor);
		}
		else
		{
			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			// Reset original jump
			TEST_RESTORE_ABORT_FRAME();
		}

		// Get return value from handle_accepted_client_connection method
		int actual_message_count = get_result_handle_accepted_client_connection();
		if (actual_message_count != message_count)
		{
			// Generate error message
			sprintf(error_message, "[PID %d] The number of messages received was not correct. Expected: %d. Actual: %d.", getpid(), message_count, actual_message_count);

			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close connection
		int close_connection_return = close(connection_descriptor);
		if (close_connection_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not close connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for child process to handle connection
		WAIT_FOR_CHILD_PID(child_pid, fork_client_connection_handler);

		// Free memory
		free(messages);
		messages = NULL;
	}
}

void test_2p_fork_client_connection_handler_invalid_connection(void)
{
	// Buffer for error messages
	char error_message[500];

	// Number of messages to be generated
	unsigned int message_count = (unsigned int)(rand() % 5 + 2);

	// Generate message
	struct message* messages = testsupport_create_test_messages(message_count);

	// Initalize shared memory to -999
	store_result_handle_accepted_client_connection(-999);

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Get socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Connect to server
		int connect_return = connect(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (connect_return == -1)
		{
			// Generate error message
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));

			// Close socket
			close(socket_descriptor);

			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(socket_settings);
		socket_settings = NULL;

		// Loop to send mesages
		for (unsigned int i = 0; i < message_count; i++)
		{
			// Send message to server
			ssize_t bytes_sent = write(socket_descriptor, &messages[i], sizeof(struct message));
			if (bytes_sent == -1)
			{
				// Generate error message
				sprintf(error_message, "[PID %d] Could not send message: %s.", getpid(), strerror(errno));

				// Close socket
				close(socket_descriptor);

				
				TEST_FAIL_MESSAGE(error_message);
			}
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			
			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory
		free(messages);
		messages = NULL;

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Get a socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Bind to socket
		int bind_return = bind(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (bind_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not bind to socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory from socket settings
		free(socket_settings);
		socket_settings = NULL;

		// Listen for connections
		int listen_return = listen(socket_descriptor, 1);
		if (listen_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not listen on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Get items for select
		fd_set select_descriptors = testsupport_build_fd_set(socket_descriptor);
		struct timeval select_timeval = testsupport_build_timeval(TIMEOUT_SELECT_SECONDS);

		// Use select to handle timeout, looping in case of EINTR signal interruption
		int select_result;
		do {
			select_result = select(socket_descriptor + 1, &select_descriptors, (fd_set*)0, (fd_set*)0, &select_timeval);
		} while (select_result == -1 && errno == EINTR);

		// See if select had error or timed out
		if (select_result < 0)
		{
			// Select encountered error
			sprintf(error_message, "Error waiting for connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}
		else if (select_result == 0)
		{
			// Select timed out
			sprintf(error_message, "Server timed out waiting for a connection on socket ID #%d-%d.", getpid(), socket_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Accept connection
		int connection_descriptor = accept(socket_descriptor, NULL, NULL);
		if (connection_descriptor == -1)
		{
			sprintf(error_message, "Could not accept connection on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Fork client connection handler with an invalid connection descriptor
		TEST_SAVE_ABORT_FRAME();
		if (TEST_PROTECT())
		{
			helper_fork_client_connection_handler(socket_descriptor, -1);
		}
		else
		{
			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			// Reset original jump
			TEST_RESTORE_ABORT_FRAME();
		}

		// Get return value from handle_accepted_client_connection method
		int actual_message_count = get_result_handle_accepted_client_connection();
		if (actual_message_count != -999)
		{
			// Generate error message
			sprintf(error_message, "[PID %d] The handle_accepted_client_connection function did not return immediately in the case of an invalid connection descriptor.", getpid());

			// Close connection
			close(connection_descriptor);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close connection
		int close_connection_return = close(connection_descriptor);
		if (close_connection_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not close connection ID #%d-%d: %s.", getpid(), connection_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for child process to handle connection
		WAIT_FOR_CHILD_PID(child_pid, fork_client_connection_handler);

		// Free memory
		free(messages);
		messages = NULL;
	}
}

void test_2q_wait_for_client_connections(void)
{
	// Buffer for error messages
	char error_message[500];

	// Number of messages to be generated
	unsigned int message_count = (unsigned int)(rand() % 5 + 2);

	// Number of clients to fork
	unsigned int client_count = (unsigned int)(rand() % 5 + 2);

	// Initalize shared value for return to 0
	initialize_result_wait_for_client_connections();

	// Generate message
	struct message* messages = testsupport_create_test_messages(message_count);

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Loop to simulate number of clients
		for (int client_number = 0; client_number < client_count; client_number++)
		{
			// Get socket
			int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
			if (socket_descriptor == -1)
			{
				sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
				
				TEST_FAIL_MESSAGE(error_message);
			}

			// Get socket address
			struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

			// Connect to server
			int connect_return = connect(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
			if (connect_return == -1)
			{
				// Generate error message
				sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));

				// Close socket
				close(socket_descriptor);

				
				TEST_FAIL_MESSAGE(error_message);
			}

			// Free memory
			free(socket_settings);
			socket_settings = NULL;

			// Loop to send mesages
			for (unsigned int i = 0; i < message_count; i++)
			{
				// Send message to server
				ssize_t bytes_sent = write(socket_descriptor, &messages[i], sizeof(struct message));
				if (bytes_sent == -1)
				{
					// Generate error message
					sprintf(error_message, "[PID %d] Could not send message: %s.", getpid(), strerror(errno));

					// Close socket
					close(socket_descriptor);

					
					TEST_FAIL_MESSAGE(error_message);
				}
			}

			// Close socket
			int close_socket_return = close(socket_descriptor);
			if (close_socket_return == -1)
			{
				sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
				
				TEST_FAIL_MESSAGE(error_message);
			}
		}

		// Free memory
		free(messages);
		messages = NULL;

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Get a socket
		int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
		if (socket_descriptor == -1)
		{
			sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Get socket address
		struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

		// Bind to socket
		int bind_return = bind(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
		if (bind_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not bind to socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Free memory from socket settings
		free(socket_settings);
		socket_settings = NULL;

		// Listen for connections
		int listen_return = listen(socket_descriptor, 1);
		if (listen_return == -1)
		{
			// Generate error message
			sprintf(error_message, "Could not listen on socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for client connections
		TEST_SAVE_ABORT_FRAME();
		if (TEST_PROTECT())
		{
			helper_wait_for_client_connections(socket_descriptor, client_count, message_count, 0);
		}
		else
		{
			// Close socket
			close(socket_descriptor);

			// Reset original jump
			TEST_RESTORE_ABORT_FRAME();
		}		

		// Get return value from handle_accepted_client_connection method
		int result = get_result_wait_for_client_connections();
		if (result != message_count * client_count)
		{
			// Generate error message
			sprintf(error_message, "The number of messages received was not correct. Expected: %d. Actual: %d.", message_count* client_count, result);

			// Close socket
			close(socket_descriptor);

			TEST_FAIL_MESSAGE(error_message);
		}

		// Close socket
		int close_socket_return = close(socket_descriptor);
		if (close_socket_return == -1)
		{
			sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
			TEST_FAIL_MESSAGE(error_message);
		}

		// Wait for child process to handle connection
		WAIT_FOR_CHILD_PID(child_pid, wait_for_client_connections);

		// Free memory
		free(messages);
		messages = NULL;
	}
}

void test_2r_run_server(void)
{
	// Buffer for error messages
	char error_message[500];

	// Number of messages to be generated
	unsigned int message_count = (unsigned int)(rand() % 5 + 2);

	// Number of clients to fork
	unsigned int client_count = (unsigned int)(rand() % 5 + 2);

	// Initalize shared value for return to 0
	initialize_result_wait_for_client_connections();

	// Fork child process to send messages
	int child_pid = fork();
	TEST_ASSERT_GREATER_OR_EQUAL_MESSAGE(0, child_pid, "Failed to fork child process.");

	// Determine if we are parent or child process
	if (child_pid == 0)
	{
		// We are the child

		// Sleep to allow parent to open socket
		usleep(10000);

		// Generate message
		struct message* messages = testsupport_create_test_messages(message_count);

		// Loop to simulate number of clients
		for (int client_number = 0; client_number < client_count; client_number++)
		{
			// Get socket
			int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
			if (socket_descriptor == -1)
			{
				sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));
				
				TEST_FAIL_MESSAGE(error_message);
			}

			// Get socket address
			struct sockaddr_in* socket_settings = testsupport_create_network_socket_address();

			// Connect to server
			int connect_return = connect(socket_descriptor, (struct sockaddr*)socket_settings, sizeof(struct sockaddr_in));
			if (connect_return == -1)
			{
				// Generate error message
				sprintf(error_message, "[PID %d] Could not open socket: %s.", getpid(), strerror(errno));

				// Close socket
				close(socket_descriptor);

				
				TEST_FAIL_MESSAGE(error_message);
			}

			// Free memory
			free(socket_settings);
			socket_settings = NULL;

			// Loop to send mesages
			for (unsigned int i = 0; i < message_count; i++)
			{
				// Send message to server
				ssize_t bytes_sent = write(socket_descriptor, &messages[i], sizeof(struct message));
				if (bytes_sent == -1)
				{
					// Generate error message
					sprintf(error_message, "[PID %d] Could not send message: %s.", getpid(), strerror(errno));

					// Close socket
					close(socket_descriptor);

					
					TEST_FAIL_MESSAGE(error_message);
				}
			}

			// Close socket
			int close_socket_return = close(socket_descriptor);
			if (close_socket_return == -1)
			{
				sprintf(error_message, "Could not close socket ID #%d-%d: %s.", getpid(), socket_descriptor, strerror(errno));
				
				TEST_FAIL_MESSAGE(error_message);
			}
		}

		// Free memory
		free(messages);
		messages = NULL;

		// End child process
		exit(0);
	}
	else
	{
		// We are the parent

		// Run server
		int return_code = helper_run_server(testvalue_server_ip, testvalue_server_port, client_count, message_count, 0);
		TEST_ASSERT_NOT_EQUAL_MESSAGE(1, return_code, "The run_server function could not bind to the socket.");
		TEST_ASSERT_NOT_EQUAL_MESSAGE(2, return_code, "The run_server function could not listen on the socket.");
		TEST_ASSERT_EQUAL_MESSAGE(0, return_code, "The run_server function did not complete successfully.");

		// Wait for child process to handle connection
		WAIT_FOR_CHILD_PID(child_pid, run_server);
	}
}

const char* helper_get_programmer_name(void)
{
	// Check if function works in forked process
	CALL_FUNCTION_STRING(get_programmer_name);

	// Return programmer name
	return get_programmer_name();

}

unsigned int helper_generate_seed(void)
{
	// Check if function works in forked process
	CALL_FUNCTION_UNSIGNED_INT(generate_seed);

	// Return seed
	return generate_seed();
}

int helper_get_socket(void)
{
	// Check if function works in forked process
	CALL_FUNCTION_INT(get_socket);

	// Get socket
	int socket_descriptor = get_socket();

	// Ensure there was not an error
	char message[500];
	sprintf(message, "[PID %d] Error opening socket: %s.", getpid(), strerror(errno));
	TEST_ASSERT_NOT_EQUAL_MESSAGE(-1, socket_descriptor, message);

	return socket_descriptor;
}

struct sockaddr_in helper_get_network_socket_address(const char* server_ip, uint16_t server_port)
{
	// Check if function works in forked process
	CALL_FUNCTION_STRUCT(get_network_socket_address, struct sockaddr_in, server_ip, server_port);

	// Return socket settings
	return get_network_socket_address(server_ip, server_port);

}

struct message helper_generate_message(void)
{
	// Check if function works in forked process
	CALL_FUNCTION_STRUCT(generate_message, struct message);

	// Get message
	struct message msg = generate_message();

	// Ensure client PID was properly stored
	TEST_ASSERT_EQUAL_MESSAGE(getpid(), msg.client_pid, "The generate_message function did not correctly store the client PID.");

	// Ensure random number is in range
	TEST_ASSERT_TRUE_MESSAGE(msg.random_number >= 0 && msg.random_number <= RAND_MAX, "The generate_message function did not return an in-range random number.");

	return msg;
}

struct message* helper_generate_multiple_messages(const unsigned int message_count)
{
	// Check if function works in forked process
	CALL_FUNCTION_POINTER_NOT_NULL(generate_multiple_messages, message_count);

	// Get messages
	struct message* messages = generate_multiple_messages(message_count);

	// Ensure messages are not null
	TEST_ASSERT_NOT_NULL_MESSAGE(messages, "The generate_multiple_messages function returned NULL.");

	// Ensure messages are in valid range
	for (unsigned int i = 0; i < message_count; i++)
	{
		// Ensure client PID was properly stored
		char message[500];
		sprintf(message, "Generated message #%d does not have the correct client PID.", i);
		TEST_ASSERT_EQUAL_MESSAGE(getpid(), messages[i].client_pid, message);

		// Ensure random number is in range
		sprintf(message, "Generated message #%d does not have a random number in the valid range.", i);
		TEST_ASSERT_TRUE_MESSAGE(messages[i].random_number >= 0 && messages[i].random_number <= RAND_MAX, message);
	}

	// Check for duplicate messages
	for (unsigned int i = 0; i < message_count; i++)
	{
		for (unsigned int j = i + 1; j < message_count; j++)
		{
			TEST_ASSERT_NOT_EQUAL_MESSAGE(messages[i].random_number, messages[j].random_number, "There were duplicate random_number values across messages.");
		}
	}

	return messages;
}

ssize_t helper_send_message(int socket_descriptor, struct message* message)
{
	// Check if function works in forked process
	CALL_FUNCTION_PRIMITIVE_WITH_RETURN(send_message, ssize_t, socket_descriptor, message);

	// Check return size matches expected
	TEST_ASSERT_EQUAL_MESSAGE(sizeof(struct message), return_value_send_message, "The send_message function did not return the expected number of bytes sent.");

	// Return message
	return return_value_send_message;

}

ssize_t helper_send_multiple_messages(int socket_descriptor, struct message* messages, const unsigned int message_count, const unsigned int message_delay)
{
	// Check if function works in forked process
	CALL_FUNCTION_PRIMITIVE_WITH_RETURN(send_multiple_messages, ssize_t, socket_descriptor, messages, message_count, message_delay);

	// Check return size matches expected
	TEST_ASSERT_EQUAL_MESSAGE(message_count * sizeof(struct message), return_value_send_multiple_messages, "The send_message function did not return the expected number of bytes sent.");

	// Do not call this function locally as it will duplicate messages
	return return_value_send_multiple_messages;
}

void helper_run_client(const char* server_ip, const uint16_t server_port, const unsigned int message_count, const unsigned int message_delay)
{
	// Check if function works in forked process
	CALL_FUNCTION_VOID(run_client, server_ip, server_port, message_count, message_delay);

	// Do not call this function locally to avoid duplicating messages
}

void helper_fork_clients(const char* server_ip, const uint16_t server_port, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay)
{
	// Check if function works in forked process
	CALL_FUNCTION_VOID(fork_clients, server_ip, server_port, client_count, message_count, message_delay);

	// Do not call this function locally to avoid duplicating messages
}

int helper_receive_messages(int connection_descriptor)
{
	// Check if function works in forked process
	CALL_FUNCTION_INT_WITH_RETURN(receive_messages, connection_descriptor);

	// Do not call this function locally to avoid duplicating messages

	return return_value_receive_messages;
}

int helper_accept_connection(int socket_descriptor)
{
	// Check if function works in forked process
	CALL_FUNCTION_INT_WITH_RETURN(accept_connection, socket_descriptor);

	// Do not call this function locally to avoid duplicating messages

	return return_value_accept_connection;
}

void helper_handle_accepted_client_connection(int socket_descriptor, int connection_descriptor)
{
	// Check if function works in forked process
	CALL_FUNCTION_VOID(handle_accepted_client_connection, socket_descriptor, connection_descriptor);

	// Do not call this function locally to avoid duplicating reads
}

void helper_fork_client_connection_handler(int socket_descriptor, int connection_descriptor)
{
	// Check if function works in forked process
	CALL_FUNCTION_VOID(fork_client_connection_handler, socket_descriptor, connection_descriptor);

	// Do not call this function locally to avoid duplicating reads
}

void helper_wait_for_client_connections(int socket_descriptor, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay)
{
	// Check if function works in forked process
	CALL_FUNCTION_VOID(wait_for_client_connections, socket_descriptor, client_count, message_count, message_delay);

	// Do not call this function locally to avoid duplicating reads
}

int helper_run_server(const char* server_ip, const uint16_t server_port, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay)
{
	// Check if function works in forked process
	CALL_FUNCTION_INT_WITH_RETURN(run_server, server_ip, server_port, client_count, message_count, message_delay);

	// Do not call this function locally to avoid duplicating reads

	return return_value_run_server;
}

fd_set testsupport_build_fd_set(int socket_descriptor)
{
	// Create file descriptor set
	fd_set rfds;
	FD_ZERO(&rfds);
	FD_SET(socket_descriptor, &rfds);

	return rfds;
}

struct timeval testsupport_build_timeval(int seconds)
{
	// Create time value
	struct timeval tv;
	tv.tv_sec = (time_t)seconds;
	tv.tv_usec = 0;

	return tv;
}

struct message testsupport_create_test_message(void)
{
	// Create struct instance
	struct message msg;
	msg.client_pid = testvalue_client_pid;
	msg.random_number = testvalue_random_number;

	return msg;
}

struct message* testsupport_create_test_messages(unsigned int message_count)
{
	// Malloc memory
	struct message* messages = malloc(message_count * sizeof(struct message));
	TEST_ASSERT_NOT_NULL_MESSAGE(messages, "Failed to allocate memory for messages.");

	// Initialize memory
	memset(messages, 0, message_count * sizeof(struct message));

	// Create messages
	for (unsigned int i = 0; i < message_count; i++)
	{
		messages[i].client_pid = testvalue_client_pid;
		messages[i].random_number = testvalue_random_number + (int)i;
	}

	return messages;
}

struct sockaddr_in* testsupport_create_network_socket_address(void)
{
	// Malloc memory
	struct sockaddr_in* socket_settings = malloc(sizeof(struct sockaddr_in));
	TEST_ASSERT_NOT_NULL_MESSAGE(socket_settings, "Failed to allocate memory for socket settings.");

	// Initialize memory
	memset(socket_settings, 0, sizeof(struct sockaddr_in));

	// Set values
	socket_settings->sin_family = 2;
	socket_settings->sin_port = htons(testvalue_server_port);
	inet_aton(testvalue_server_ip, &(socket_settings->sin_addr));

	return socket_settings;
}
