import java.util.*;

class Room {
    int roomNumber;
    String type;
    double price;
    boolean isAvailable;

    Room(int rn, String t, double p, boolean a) {
        roomNumber = rn;
        type = t;
        price = p;
        isAvailable = a;
    }

    void display() {
        System.out.println(roomNumber + "\t" + type + "\t" + price + "\t" + (isAvailable ? "Yes" : "No"));
    }
}

class Booking {
    String customerName;
    int roomNumber;
    int days;
    double totalPrice;

    Booking(String name, int room, int d, double price) {
        customerName = name;
        roomNumber = room;
        days = d;
        totalPrice = price;
    }

    void display() {
        System.out.println("Customer: " + customerName);
        System.out.println("Room No: " + roomNumber);
        System.out.println("Days: " + days);
        System.out.println("Total Price: " + totalPrice);
        System.out.println("------------------------");
    }
}

public class Hotel {
    static ArrayList<Room> rooms = new ArrayList<>();
    static ArrayList<Booking> bookings = new ArrayList<>();
    static Scanner sc = new Scanner(System.in);

    public static void main(String[] args) {

        // Rooms
        rooms.add(new Room(101, "Single", 1200, true));
        rooms.add(new Room(102, "Double", 2000, true));
        rooms.add(new Room(103, "Suite", 3500, false));
        rooms.add(new Room(104, "Single", 1200, true));
        rooms.add(new Room(105, "Double", 2000, false));
        rooms.add(new Room(106, "Suite", 3500, true));

        int choice;

        while (true) {
            System.out.println("\n--- HOTEL BOOKING SYSTEM ---");
            System.out.println("1. Show Rooms");
            System.out.println("2. Book Room");
            System.out.println("3. Cancel Booking");
            System.out.println("4. Exit");
            System.out.print("Enter choice: ");
            choice = sc.nextInt();

            switch (choice) {
                case 1: showRooms(); break;
                case 2: bookRoom(); break;
                case 3: cancelBooking(); break;
                case 4: 
                    System.out.println("Goodbye!");
                    return;
                default:
                    System.out.println("Invalid choice!");
            }
        }
    }

    // Show rooms in table format
    static void showRooms() {
        System.out.println("\nRoom\tType\tPrice\tAvailable");
        System.out.println("-----------------------------------");
        for (Room r : rooms) {
            r.display();
        }
    }

    // Book a room
    static void bookRoom() {
        System.out.print("Enter your name: ");
        sc.nextLine(); 
        String name = sc.nextLine();

        System.out.print("Enter room number: ");
        int rn = sc.nextInt();

        Room chosen = null;

        for (Room r : rooms) {
            if (r.roomNumber == rn) {
                chosen = r;
            }
        }

        if (chosen == null) {
            System.out.println("Room not found!");
            return;
        }

        if (!chosen.isAvailable) {
            System.out.println("Room already booked!");
            return;
        }

        System.out.print("Enter number of days: ");
        int days = sc.nextInt();

        double total = days * chosen.price;

        Booking b = new Booking(name, rn, days, total);
        bookings.add(b);
        chosen.isAvailable = false;

        System.out.println("\nBooking Successful!");
        b.display();
    }

    // Cancel booking
    static void cancelBooking() {
        System.out.print("Enter room number to cancel: ");
        int rn = sc.nextInt();

        Booking found = null;

        for (Booking b : bookings) {
            if (b.roomNumber == rn) {
                found = b;
                break;
            }
        }

        if (found == null) {
            System.out.println("No booking for this room!");
            return;
        }

        bookings.remove(found);

        for (Room r : rooms) {
            if (r.roomNumber == rn) {
                r.isAvailable = true;
            }
        }

        System.out.println("Booking cancelled!");
    }
}
