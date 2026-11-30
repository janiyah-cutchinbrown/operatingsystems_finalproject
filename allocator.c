#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// JCB-defines the structure to represent a single block of memory
typedef struct Block {
	// JCB-stores the starting address of the memory block
	int start;
	
	// JCB-stores the size of memory block
	int size;

	// JCB-stores the name of the process assigned to this block
	char process[20];

	// JCB-1 means the block is free, 0 means it is allocated 
	int is_free;

	// JCB-points to the next block in the linked list 
	struct Block *next;
} Block;

int main(int argc, char *argv[]) {
	// JCB-checks whether the user provided exactly one argument
	// argc should equal 2 because the program name is also counted
	if (argc != 2) {
		printf("Usage: ./allocator <memory_size>\n");
		return 1;
	}

	// JCB-converts the memory size argument from a string to an integer 
	int memory_size= atoi(argv[1]);

	// JCB-checks whether the requested memory size is greater than 0
	// memory cannot be initialized with 0 or a neg. size
	if (memory_size <= 0) {
		printf("Error: Memory size must be greater than zero.\n");

		return 1;
	}

	// JCB-displays message that the memory block has been successfully initialized 
	printf("Memory initialized with %d bytes. \n", memory_size);

	// JCB-dynamically allocates enough memory to store on Block structure 
	// malloc returns a pointer to the newly allocated structer
	// this structure represents the initial region of simulated memory 
	Block *head = malloc(sizeof(Block));

	// JCB-checks whether malloc successfully allocated memory for the structure 
	// malloc returns NULL if the allocation fails 
	if (head == NULL) {
		// JCB-displays message if structure could not be created 
		printf("Error: Failed to initialize memory block.\n");
		return 1;
	}

	// JCB-set starting address of first memory block to 0
	head->start = 0;
	
	// JCB-set the size of the block = to total simulated memory
	// initially, the entire memory region is available
	head->size = memory_size;

	// JCB-stores an empty string because no one process owns the block yet 
	strcpy(head->process, "");

	// JCB-marks the entire memory block as free; a value 1 indicates block is available
	// for allocation
	head->is_free = 1;
	
	// JCB-sets the next pointer to NULL because there is no additional blocks 
	// the linked list currently contains only one memory region 
	head->next = NULL;

	// JCB-confirms that the initial free memory block was created 
	printf("Initial free memory block created successfully.\n");

	// JCB-array to store commands entered by the user 
	char command[100];

	while (1) {
		// JCB-display the command prompt
		printf("allocator>");

		// JCB-reads the line of user input
		if (fgets(command, sizeof(command), stdin) == NULL) {
			break;
		}

		// JCB-removes the newline character added when the user presses Enter 
		// find the position of the newline character in the string 
		command[strcspn(command, "\n")] = '\0';
		
		// JCB-compares the entered command with the exit command
		// returns 0 when both strings are identical
		if (strcmp(command, "X") == 0) {
			// JCB-display message that program is exiting
			printf("Exiting memory allocator.\n");

			break;
		}

		// JCB-checks whether the user entered the STAT command
		else if (strcmp(command, "STAT") == 0) {
			// JCB-create a temporary pointer that starts at the first memory block
			// this pointer allows us to traverse the linked list 
			// using current prevents changing the og pointer 
			Block *current = head;

			// JCB-continues looping as long as their is a memory block to examine
			while (current != NULL) {
				// JCB-calculate the final address of the current memory block
				// subtracting one is necessary because addresses start at 0
				int end = current->start + current->size - 1;

				// JCB-checks whether the current memory block is free 
				// a value of 1 means no process currently occupies this region
				if (current->is_free == 1) {
					// JCB-display the starting and ending addresses of unused memory
					printf("Addresses [%d:%d] Unused\n",
						current->start, end);
				}

				// JCB-executes when the memory block is allocated to a process
				else {
					// JCB-displays the address range and the name of the process
					// the process name is stored in the current block ctructure
					printf("Addresses [%d:%d] Process %s\n", 
						current->start, end, current->process);
				}

				// JCB-moves the temporary pointer to the next memory block
				// this allows the loop to examine every region in address order
				current = current->next;
			}
		}

		else if (strncmp(command, "RQ ", 3) == 0) {
			// JCB-stores the name of the process requesting memory
			char process[20];
			//JCB-stores the number of bytes requested by the process
			int requested_size;
			// JCB-stores the selected memory allocation strategy
			char strategy;
			// JCB-stores any unexpected additional output
			char extra;

			// JCB-extracts the process name, requested size, and strategy
			// command + 3 skips the RQ portion of the command
			// %19s limits the process name to 19 characters
			// %d reads the requested memory size as an integer
			// %c reads the allocation strategy as a character 
			int result = sscanf(command + 3, "%19s %d %c %c",
						process, &requested_size,
						&strategy, &extra);

			// JCB-rejects the command if it does not contain exactly 
			// three valid arguments 
			if (result != 3) {
				printf("Error: Usage RQ <process> <size> <F/B/W>\n");
				continue;
			}

			// JCB-ensure that the requested memory size is positive 
			if (requested_size <= 0) {
				printf("Error: Invalid memory size.\n");
				continue;
			}

			// JCB-checks whether the allocation strategy is valid 
			if (strategy != 'F' && strategy != 'B' && strategy != 'W') {
				printf("Error: Invalid allocation strategy.\n");
				continue;
			}

			// JCB-temporarily rejects worst fit
					// if (strategy == 'W') {
					// 	printf("Allocation strategy not implemented yet.\n");
					// 	continue;
					// }

			// JCB-creates a temporary pointer to traverse the linked list 
			// this prevents the original head pointer from being changed 
			Block *current = head;
			
			// JCB-stores the memory block selected for allocation
			// NULL indicates that not suitable block has been found
			Block *selected = NULL;

			// JCB-searches the linked list for an existing process
			// with the same name as the requesting process 
			while (current != NULL) {
				// JCB-checks whether the current block is allocated
				// and belongs to the requesting process
				if (current->is_free == 0 && 
					strcmp(current->process, process) == 0) {
					break;
				}
			
				// JCB-advances to next memory block 
				current = current->next;
			}

			// JCB-rejects he duplicate process names so that each process
			// can be uniquely identified when releasing memory 
			if (current != NULL) {
				printf("Error: Process already exists.\n");
				continue;
			}

			// JCB-resets the temporary pointer to the beginning 
			// of the linked list before searching for free memory 
			current = head; 

			//AT-Best-fit allocation algorithm
			if (strategy == 'B') {
				while (current != NULL) 
				{

					if (current->is_free == 1 &&
						current->size >= requested_size) 
						{
						if (selected == NULL ||
							current->size < selected->size) 
						{
							selected = current;
						}
					}

					//AT-Moves to the next memory block
					current = current->next;
				}
			}

			//AT-Worst-fit alloaction algorithm 
			if (strategy == 'W') 
			{
				while (current != NULL)
				{
					//AT-Checks if block is open and large enough
					if (current->is_free == 1  && current->size >= requested_size)
					{
						if (selected == NULL || current->size > selected->size) 
								selected = current;
						
					}
					//AT-Moves to the next memory block
					current = current->next;
				}
			}


			
			// JCB-first-fit allocation algorithm
			// searches memory blocks in increasing address order 
			while (current != NULL) {
				// JCB-checks whether the current block is free 
				// and large enough to satisfy the memory request 
				if (current->is_free == 1 && 
					current->size >= requested_size) {
					// JCB-selects the first suitable memory block 
					selected = current;

					// JCB-immediately stops searching because the first fit 
					// does not examine blocks after finding a match 
					break;
				}

				// JCB-advances to the next block if the current 
				// block is occupied or too small
				current = current->next;
			}
			
			// JCB-rejects the request if no suitable contiguous 
			// region of memory was found 
			if (selected == NULL) {
				printf("Error: Insufficient contiguous memory.\n");
				continue;
			}

			// JCB-checks whether the selected block is larger 
			// than the amount of memory requested 
			if (selected->size > requested_size) {
				// JCB-creates a new linked-list node to represent 
				// the remaining unused portion of the selected block 
				Block *remaining = malloc(sizeof(Block));
			
				// JCB-checks whether the new node was successfully created
				if (remaining == NULL) {
					printf("Error: Failed to create a memory block.\n");
					continue;
				}

				// JCB-calculates the starting address of the remaining block
				// by adding the requested size to the selected block's
				// original starting address 
				remaining->start = selected->start + requested_size;

				// JCB-calculates how much unused memory remains 
				// after satisfying the process's request 
				remaining->size = selected->size - requested_size;

				// JCB-marks the remaining memory block as available 
				remaining->is_free = 1; 

				// JCB-assigns an empty process name because the remaining block is not allocated
				strcpy(remaining->process, "");
			
				// JCB-connects the remaining block to the block 
				// that originally followed the selected block 
				remaining->next = selected->next;

				// JCB-inserts the remaining block immediately after 
				// the selected block in the linked list 
				selected->next = remaining; 

				// JCB-reduces the selected block's size to exactly
				// the number of bytes requested by the process 
				selected->size = requested_size;
			}

			// JCB-marks the selected memory block as allocated 
			selected->is_free = 0;

			// JCB-assigns the requesting process to the selected block
			strcpy(selected->process, process);

			// JCB-confirms the memory request was successful
			printf("Memory allocated successfully to %s.\n", process);
		} 
		
		//AT-Release memory command 
		else if (strncmp(command, "RL ", 3) ==0 )
		{
			char process[20];

			//AT-Reads the process name from the command
			if (sscanf(command + 3, "%19s", process) != 1)
			{
				printf("Error: Usage RL <process>\n");
				continue;
			}

			//AT-Starts at the first memory block
			Block *current = head;

			//AT-Searched for process
			while (current != NULL)
			{
				if (current->is_free == 0 && strcmp(current->process, process) ==0)
					break;

				current = current->next;
			}

			//AT-Checks if the process was found
			if (current == NULL)
			{
				printf("Error: Process not found.\n");
				continue;
			}

			//AT-Marks the memory block as free
			current->is_free = 1;

			//AT-Remove prcoess name
			current->process[0] = '\0';
			
			//AT-Start first memeory block
			current = head;

			//AT-Merges free memory blocks
			while (current != NULL && current->next != NULL)
			{
				if (current->is_free == 1 && current->next->is_free == 1)
				{
					Block *temp = current->next;

					current->size = current->size + temp->size;

					current->next = temp->next;
					free(temp);
				}
				else
					current = current->next;

			}

			//AT-Checks memory was released
			printf("Memory released suucessfully from %s. \n", process);

		}

		//AT-Memory compaction command
		else if (strcmp(command, "C") == 0)
		{
			Block *current = head;
			Block *previous = NULL;

			int address = 0;

			int free_size = 0; 

			while (current != NULL)
			{
				//AT-Checks if the memory block is allocated
				if (current->is_free == 0)
				{
					current->start = address;
					address = address + current->size;

					previous = current;
					current = current->next;
				}
				else
				{
					free_size = free_size + current->size;

					Block *temp =current;
					current = current->next;

					if (previous ==NULL)
						head = current;
					else
						previous->next = current;

					free(temp);
				}
			}

			//AT-Creates large unsued memory block
			if (free_size > 0)
			{
				Block *remaining = malloc(sizeof(Block));

				if (remaining == NULL)
				{
					printf("Error: Failed to create memory block.\n");
					return 1;
				}

				remaining->start = address;
				remaining->size = free_size;
				remaining->is_free = 1;
				remaining->process[0] = '\0';
				remaining->next = NULL;

				if (previous == NULL)
					head = remaining;

				else
					previous->next = remaining;

			}

			printf("Memory compaacted successfully.\n");
		}

		// JCB-handles commands that have not been implemented yet
		else {
			// JCB-informs the user that the entered command is not currently supportes
			printf("Command not recognized or not implemented yet.\n");	
		}
	}

	// JCB-continues until every node in the linked list has been released 
	while (head != NULL) {
		// JCB-saves the address of the next block before freeing 
		// the current block so the remaining list is not lost 
		Block *temp = head->next;
	
		// JCB-releases the memory occupied by the current structure 
		free(head);
		
		// JCB-moves the head pointer to the next memory block 
		head = temp;
	}

	return 0;
}
