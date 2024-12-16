/*
*	Author: Chris Jones
*	Date: 12/10/2024
*	Purpose: Homework 3 File
*/

#include "hw3_rnp.h"
#include <time.h>

/**
 * @brief Get name of programmer
 * @return String with the name of the programmer.
 */
const char* get_programmer_name(void) {
	return "Christopher Jones";
}

/**
 * @brief Generate a value to use in seeding the random number generator
 * @return Value for seeding random number generator
*/
unsigned int generate_seed(void) {
	// use clock_gettime instead of time(NULL) for more frequent generations, this took a while to figure out
	struct timespec ts;
	clock_gettime(CLOCK_REALTIME, &ts);
	return (unsigned int)(ts.tv_nsec);
}


/**
 * @brief Gets a socket to use for network communication
 * @return Descriptor for open socket
*/
int get_socket(void) {
	// get a network stream (TCP) socket.
	int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);

	// if there was an error getting the socket:
	if (socket_descriptor == -1) {
		// display an error message 
		printf("[PID %d] Could not get socket: %s.\n", getpid(), strerror(errno));
		return -1;
	}

	// return the socket descriptor
	return socket_descriptor;
}

/**
 * @brief Gets a sockaddr_in struct populated with the specified server IP and port
 * @param server_ip IPv4 address of server
 * @param server_port Port of server
 * @return Structure for use in connecting or binding to socket
*/
struct sockaddr_in get_network_socket_address(const char* server_ip, const uint16_t server_port) {
	// create and populate a sockaddr_in struct instance with parameter fields
	struct sockaddr_in address;

	// clear memory
	memset(&address, 0, sizeof(address));

	// set family type
	address.sin_family = AF_INET;

	// connect to the port
	address.sin_port = htons(server_port);

	// store converted server ip string to a network address and store in the struct
	inet_aton(server_ip, &(address.sin_addr));

	// return the populated struct
	return address;
}

/**
 * @brief Generates message to be sent
 * @return Message to be sent
*/
struct message generate_message(void) {

	// seed the random number generator
	srand(generate_seed());

	// create message struct
	struct message msg;

	// initialize fields
	msg.client_pid = getpid();
	msg.random_number = rand();

	// return struct
	return msg;
}

/**
 * @brief Generates multiple new messages
 * @param message_count Number of messages to generate
 * @return Array of generated messages
 */
struct message* generate_multiple_messages(const unsigned int message_count) {
	
	// create message ptr
	struct message* msgs = malloc(sizeof(struct message) * message_count);

	// throw error if malloc fails
	if (msgs == NULL) {
		printf("[PID: %d] ERROR: %s", getpid(), strerror(errno));
		exit(EXIT_MALLOC_FAILED);
	}
	
	// generate specified # of messages
	for (int i = 0; i < message_count; i++) {
		msgs[i] = generate_message();
	}

	// return ptr
	return msgs;
}

/**
 * @brief Sends one messages to server over specified socket
 * @param message Message to send
 * @return Number of bytes sent
 */
ssize_t send_message(int socket_descriptor, struct message* message) {
	
	// send message and record bytes written
	ssize_t bytes_written = write(socket_descriptor, message, sizeof(*message));

	// if message could not be sent, display error message but do not exit
	if (bytes_written == -1) {
		printf("[PID %d] Could not send message \"%d\": %s.\n", getpid(), message, strerror(errno));
	}

	// return the number of bytes sent
	return bytes_written;
}

/**
 * @brief Sends multiple messages to server over specified socket
 * @param messages Array of messages to send
 * @param message_count Number of messages to send
 * @param message_delay Number of seconds to wait between sending each message
 * @return Total number of bytes sent from all messages
 */
ssize_t send_multiple_messages(int socket_descriptor, struct message* messages, const unsigned int message_count, const unsigned int message_delay) {
	
	// create variable for byte total
	ssize_t total_bytes_written = 0;
	
	// write all messages and record bytes written
	for (int i = 0; i < message_count; i++) {
		total_bytes_written += send_message(socket_descriptor, &messages[i]);
		sleep(message_delay);
	}

	// return the total number of bytes sent from all messages
	return total_bytes_written;
}

/**
 * @brief Runs client for sending message
 * @param message_count Number of messages to be sent
 * @param server_ip IPv4 address of server to send messages to
 * @param server_port Port of server to send messages to
 * @param message_delay Number of seconds to wait between sending each message
*/
void run_client(const char* server_ip, const uint16_t server_port, const unsigned int message_count, const unsigned int message_delay) {
	// print a status message indicating that the process is a client and include its PID
	printf("[PID %d] This is a client process.\n", getpid());

	// seed the random number generator
	srand(generate_seed());

	// sleep for 1 second to allow the server time to begin listening for connections
	sleep(1);

	// obtain a socket descriptor
	int socket_descriptor = get_socket();

	// build a struct sockaddr_in instance
	struct sockaddr_in address = get_network_socket_address(server_ip, server_port);

	// connect to a socket using the POSIX connect function, 
	// passing it the received socket descriptor and socket address settings
	int status = connect(socket_descriptor, (struct sockaddr*)&address, sizeof(address));

	// if there was an error, display a message and exit
	if (status == -1) {
		printf("[Client %d] Could not connect to server: %s.\n", getpid(), strerror(errno));
		exit(1);
	}

	// generate message_count amount of messages
	struct message* messages = generate_multiple_messages(message_count);

	// send messages
	send_multiple_messages(socket_descriptor, messages, message_count, message_delay);

	// close the socket
	status = close(socket_descriptor);

	// if the socket could not close, display an error message
	if (status == -1) {
		printf("[PID %d] Could not close socket or connection ID #%d-%d: %s.\n", getpid(), getpid(), socket_descriptor, strerror(errno));
	}

	// exit
	exit(0);
}

/**
 * @brief Fork clients for sending messages
 * @param server_ip IPv4 address of server to send messages to
 * @param server_port Port of server to send messages to
 * @param client_count Number of forked clients to send messages
 * @param message_count Number of messages to be sent
 * @param message_delay Number of seconds to wait between sending each message
*/
void fork_clients(const char* server_ip, const uint16_t server_port, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay) {
	
	// fork the specified number of child processes (clients)
	pid_t pid;
	for (int i = 0; i < client_count; i++) {
		pid = fork();

		// if error, display message
		if (pid == -1) {
			printf("Error forking client process.\n");
		}
		else if (pid == 0) {
			// have each new child process call the run_client function
			run_client(server_ip, server_port, message_count, message_delay);
		}
	}
}

/**
 * @brief Receives messages over an accepted connection
 * @param connection_descriptor  Connection to receive messages from
 * @return Number of received messages
*/
int receive_messages(int connection_descriptor) {
	// keep track of the number of received messages
	int msgCt = 0;

	// loop to receive and print each received message
	struct message message;
	ssize_t message_size;
	while ((message_size = read(connection_descriptor, &message, sizeof(message))) > 0) {
		// indicate message was received and increment message count
		printf("[Handler %d] Received value %d from Client PID %d.\n", getpid(), message, getpid());
		msgCt++;
	}
	if (message_size == -1) {
		// if there was an error, display a message but do not exit.
		printf("[PID %d] Error receiving messages: %s\n.", getpid(), strerror(errno));
	}

	// return the number of received messages
	return msgCt;
}

/**
 * @brief Waits for and then accepts incoming connection from one client
 * @param socket_descriptor Socket to wait for connection on
 * @return Descriptor for accepted connection, or -1 if there was an error
*/
int accept_connection(int socket_descriptor) {

	// create socket address struct instance
	struct sockaddr_in client_address;

	// clear memory
	memset(&client_address, 0, sizeof(client_address));

	// create client address size variable
	socklen_t client_address_size = sizeof(client_address);

	// accept connection
	int connection_descriptor = accept(socket_descriptor, &client_address, &client_address_size);
	
	// if an error occured, display a message and return -1
	if (connection_descriptor == -1) {
		printf("[Server %d] Error accepting connection: %s.\n", getpid(), strerror(errno));
		return -1;
	}
	
	// otherwise, return the connection descriptor
	return connection_descriptor;
}

/**
 * @brief Handles an already accepted client connection
 * @param socket_descriptor Descriptor for listening socket
 * @param connection_descriptor Descriptor for accepted connection
*/
void handle_accepted_client_connection(int socket_descriptor, int connection_descriptor) {
	// stop listening for incoming connections
	close(socket_descriptor);

	// receive messages from the connected client
	int received_messages_count = receive_messages(connection_descriptor);

	// store result handle accepted client connection
	store_result_handle_accepted_client_connection(received_messages_count);

	// print the handler PID and number of received messages.
	printf("[Handler %d] Receieved %d messages.\n", getpid(), received_messages_count);

	// stop receiving additional messgaes
	close(connection_descriptor);

	// print a status message indicating the handler PID is terminating
	printf("[Handler %d] Handler process terminating.\n", getpid());

	// exit successfully
	exit(0);
}

/**
 * @brief Fork process to handle incoming client connection
 * @param socket_descriptor Descriptor for listening socket
 * @param connection_descriptor Descriptor for accepted connection
*/
void fork_client_connection_handler(int socket_descriptor, int connection_descriptor) {
	// return immedately if connection_descriptor is not valid
	if (connection_descriptor == -1) {
		return;
	}

	// fork a new child process to handle the newly accepeted connection
	pid_t pid = fork();

	// if the process could not be forked, display a message and exit
	if (pid == -1) {
		printf("[PID %d] Error forking child process: %s.\n", getpid(), strerror(errno));
		exit(EXIT_FORK_FAILED);
	}
	else if (pid == 0) {
		// communicate with the client in child process
		handle_accepted_client_connection(socket_descriptor, connection_descriptor);
	}
	else {
		// close connection descriptor within the parent process
		close(connection_descriptor);
	}
}


/**
 * @brief Waiting listening for incoming connections
 * @param socket_descriptor Socket to wait for connection on
 * @param client_count Number of forked clients that will send messages
 * @param message_count Number of messages that will be sent
 * @param message_delay Number of seconds to wait between sending each message
*/
void wait_for_client_connections(int socket_descriptor, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay) {
	
	// variable for storing each accepted connection descriptor
	int connection_descriptor; 

	// for each client:
	for (int i = 0; i < client_count; i++) {
		// wait for a new incoming connection
		connection_descriptor = accept_connection(socket_descriptor);

		// create a new process for handling each accepted connection
		fork_client_connection_handler(socket_descriptor, connection_descriptor);
	}

	// sleep to ensure each client has enough time to finish
	sleep((message_count * message_delay * 1.5) + 1.0);
}

/**
 * @brief Runs server for receiving messages
 * @param server_ip IPv4 address for server to listen on
 * @param server_port Port for server to listen on
 * @param client_count Number of forked clients that will send messages
 * @param message_count Number of messages that will be sent
 * @param message_delay Number of seconds to wait between sending each message
 * @return Status, with 0 indicating success
*/
int run_server(const char* server_ip, const uint16_t server_port, const unsigned int client_count, const unsigned int message_count, const unsigned int message_delay) {
	// print a status message
	printf("[Server %d] This process is a server.\n", getpid());

	// obtain a socket descriptor
	int socket_descriptor = get_socket();

	// obtain socket address
	struct sockaddr_in address = get_network_socket_address(server_ip, server_port);

	// bind to a socket
	int status = bind(socket_descriptor, (struct sockaddr*)&address, sizeof(address));
	
	// if error, print message and return 1.
	if (status == -1) {
		printf("[PID %d] Could not bind to socket ID #%d-%d: %s.\n", getpid(), getpid(), socket_descriptor, strerror(errno));
		return 1;
	}

	// listen on the bound socket for incoming client connection requests.
	// allow up to client_count clients to queue up.
	status = listen(socket_descriptor, client_count);

	// if error, print message and return 2.
	if (status == -1) {
		printf("[Server %d] Could not listen for connections: %s.\n", getpid(), strerror(errno));
		return 2;
	}

	// print a message indicating that the server is listening for connections
	printf("[Server %d] Listening for connections.\n", getpid());

	// wait for clients to connect on the bound socket
	wait_for_client_connections(socket_descriptor, client_count, message_count, message_delay);

	// close the bound socket
	close(socket_descriptor);

	// indicate the server is terminating
	printf("[Server %d] Server terminating.\n", getpid());

	// return successfully
	return 0;
}