import java.util.*;
import java.io.*;

public class SocialGraph {

    private ArrayList<ArrayList<Integer>> adjList;
    private int numAccounts; // Variable 'n' from the spec

    // CONSTRUCTOR
    public SocialGraph() {
        this.adjList = new ArrayList<>();
        this.numAccounts = 0;
    }

    // Part 1 - loading graph
    public void loadData(String filename) {
        try {
            File file = new File(filename);
            Scanner fileScanner = new Scanner(file);

            // Check if the file starts with an integer
            if (fileScanner.hasNextInt()) {
                numAccounts = fileScanner.nextInt();
                int numFriendships = fileScanner.nextInt();

                // initialize the adjacency list for 'n' users
                // this prevents IndexOutOfBounds errors later
                adjList.clear(); // clear old data if reloading
                for (int i = 0; i < numAccounts; i++) {
                    adjList.add(new ArrayList<>());
                }

                // read the connections
                for (int i = 0; i < numFriendships; i++) {
                    // Safety check: ensure there are enough integers left
                    if (fileScanner.hasNextInt()) {
                        int u = fileScanner.nextInt();
                        int v = fileScanner.nextInt();

                        // Validation: check if u and v are within valid range
                        if (u >= 0 && u < numAccounts && v >= 0 && v < numAccounts) {
                            // add edge u -> v (only if not already present)
                            if (!adjList.get(u).contains(v)) {
                                adjList.get(u).add(v);
                            }

                            // add edge v -> u (bi-directional, only if not already present)
                            if (!adjList.get(v).contains(u)) {
                                adjList.get(v).add(u);
                            }
                        }
                    }
                }

                System.out.println("Graph loaded successfully!");
            } else {
                // Handle cases where the file is found but format is wrong
                System.out.println("Error: File found, but it is empty or does not start with an integer (n).");
            }
            fileScanner.close();
        } catch (FileNotFoundException e) {
            System.out.println("Error: File not found. Please check the filename and try again.");
        } catch (Exception e) {
            System.out.println("Error: An unexpected error occurred while reading the file.");
            e.printStackTrace();
        }
    }

    // Part 2: display friends list
    public void displayFriends(int id) {
        // Validation: Check if graph is loaded first
        if (adjList.isEmpty()) {
            System.out.println("Error: No graph loaded. Please load a file first.");
            return;
        }

        if (id < 0 || id >= numAccounts) {
            System.out.println("Error: Person ID " + id + " does not exist.");
            return;
        }

        ArrayList<Integer> friends = adjList.get(id);

        // Display count
        System.out.println("Person " + id + " has " + friends.size() + " friends!");

        // Display list
        System.out.print("List of friends: ");
        for (int i = 0; i < friends.size(); i++) {
            System.out.print(friends.get(i));
            if (i < friends.size() - 1) {
                System.out.print(" ");
            }
        }
        System.out.println(); // New line for formatting
    }

    // ---------------------------------------------------
    // Part 3: display connection for pathfinding
    // ---------------------------------------------------
    public void checkConnection(int startId, int endId) {
        // Validation: Check if graph is loaded
        if (adjList.isEmpty()) {
            System.out.println("Error: No graph loaded. Please load a file first.");
            return;
        }

        // Validation: Check bounds
        if (startId < 0 || startId >= numAccounts || endId < 0 || endId >= numAccounts) {
            System.out.println("Error: One or both IDs do not exist.");
            return;
        }

        if (startId == endId) {
            System.out.println("They are the same person!");
            return;
        }

        // setup BFS Structures
        boolean[] visited = new boolean[numAccounts];
        int[] parent = new int[numAccounts]; // to retrace the path
        Arrays.fill(parent, -1); // initialize parents to -1

        Queue<Integer> queue = new LinkedList<>();

        // start BFS
        visited[startId] = true;
        queue.add(startId);
        boolean found = false;

        while (!queue.isEmpty()) {
            int current = queue.poll();

            // stop if we found the target
            if (current == endId) {
                found = true;
                break;
            }

            // check neighbors
            for (int neighbor : adjList.get(current)) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    parent[neighbor] = current; // mark who discovered this neighbor
                    queue.add(neighbor);
                }
            }
        }

        // path reconstruction for backtracking
        if (found) {
            System.out.println("There is a connection from " + startId + " to " + endId + "!");

            ArrayList<Integer> path = new ArrayList<>();
            int crawl = endId;
            path.add(crawl);

            while (parent[crawl] != -1) {
                path.add(parent[crawl]);
                crawl = parent[crawl];
            }

            // The path is currently: End -> ... -> Start
            // We want to print: Start -> ... -> End
            Collections.reverse(path);

            // Print format per spec: "A is friends with B"
            for (int i = 0; i < path.size() - 1; i++) {
                System.out.println(path.get(i) + " is friends with " + path.get(i + 1));
            }
        } else {
            System.out.println("Cannot find a connection between " + startId + " and " + endId);
        }
    }

    // main
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        SocialGraph graph = new SocialGraph();
        boolean running = true;

        System.out.print("Input file path: ");
        String filename = input.nextLine(); // Changed from next() to nextLine() to handle paths with spaces
        graph.loadData(filename);

        while (running) {
            System.out.println("\nMAIN MENU");
            System.out.println("[1] Get friend list");
            System.out.println("[2] Get connection");
            System.out.println("[3] Exit");
            System.out.print("Enter your choice: ");

            int choice = 0;
            if (input.hasNextInt()) {
                choice = input.nextInt();
            } else {
                input.next(); // consume invalid input
            }

            switch (choice) {
                case 1:
                    System.out.print("Enter ID of person: ");
                    if (input.hasNextInt()) {
                        int id = input.nextInt();
                        graph.displayFriends(id);
                    } else {
                        System.out.println("Invalid ID format.");
                        input.next();
                    }
                    break;
                case 2:
                    System.out.print("Enter ID of first person: ");
                    if (input.hasNextInt()) {
                        int start = input.nextInt();
                        System.out.print("Enter ID of second person: ");
                        if (input.hasNextInt()) {
                            int end = input.nextInt();
                            graph.checkConnection(start, end);
                        } else {
                            System.out.println("Invalid ID format.");
                            input.next();
                        }
                    } else {
                        System.out.println("Invalid ID format.");
                        input.next();
                    }
                    break;
                case 3:
                    running = false;
                    System.out.println("Exiting program.");
                    break;
                default:
                    System.out.println("Invalid choice.");
            }
        }
        input.close();
    }
}
