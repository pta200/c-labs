# include <stdio.h>
# include <assert.h>
# include <stdlib.h>
# include <errno.h>
# include <string.h>
#include <uuid/uuid.h>

#define MAX_DATA 512
#define MAX_ROWS 100

typedef struct Address {
    uuid_t id;
    int set;
    char name[MAX_DATA];
    char email[MAX_DATA];
} Address;

typedef struct Database {
    Address rows[MAX_ROWS];
} Database;

typedef struct Connection {
    FILE *file;
    Database *db;
} Connection;

void close_database(Connection *conn) {
    if (conn) {
        if (conn->file) {
            fclose(conn->file);
        }
        if (conn->db) {
            free(conn->db);
        }
        free(conn);
    }
}

void die(const char *message, Connection *conn) {
    if (errno) {
        perror(message);
    } else {
        printf("ERROR: %s\n", message);
    }

    if (conn != NULL)  close_database(conn);

    exit(1);
}

void print_address (Address *addr) {
    char s_uuid[37]; 
    uuid_unparse(addr->id, s_uuid); // Converts binary UUID to string format
    printf("%s %s %s\n", s_uuid, addr->name, addr->email);
}

void load_database(Connection *conn) {
    int rc = fread(conn->db, sizeof(Database), 1, conn->file);
    if (rc != 1)
        die("Failed to load database", conn);
}

Connection *open_database(const char *filename, char mode) {
    // mem allocate conn struct
    Connection *conn = malloc(sizeof(Connection));
    if (!conn)
        die("failed to initialize connection", conn);

    conn->db = malloc(sizeof(Database));
    if (!conn->db)
        die("failled to initialize database", conn);

    if (mode == 'c') {
        conn->file = fopen(filename, "w");
    } else {
        conn->file = fopen(filename, "r+");

        if (conn->file) {
            load_database(conn);
        }

    }

    if (!conn->file)
        die("Failed to open database file", conn);
    
    return conn;
}


void write_database(Connection *conn) {
    rewind(conn->file);

    int rc = fwrite(conn->db, sizeof(Database), 1, conn->file);
    if (rc != 1)
        die("Failed to write database", conn);

    rc = fflush(conn->file);
    if (rc == -1)
        die("Cannont flush database", conn);
}

void create_database(Connection *conn) {
    for (int i=0; i < MAX_ROWS; i++) {
        Address *address = malloc(sizeof(Address));
        uuid_generate(address->id);
        address->set = 0;
        print_address(address);
        conn->db->rows[i] = *address;
    }
}

void set_database(Connection *conn, int index, const char *name, const char *email) {
    printf("ROW %d", index);
    Address *addr = &conn->db->rows[index];
    if (addr->set)
        die("Already set, delete first", conn);

    char *res = strcpy(addr->name, name);
    if (!res)
        die("Failed to copy name", conn);

    res = strcpy(addr->email, email);
    if (!res)
        die("Failed to copy email", conn);

    print_address(addr);
    addr->set = 1;
}

void get_database(Connection *conn, int index) {

    Address *addr = &conn->db->rows[index];

    if (addr->set) {
        print_address(addr);
    } else {
        die("ID not set", conn);
    }
    
}

void delete_database(Connection *conn, int i) {
    Address *address = malloc(sizeof(Address));
    uuid_generate(address->id);
    address->set = 0;
    conn->db->rows[i] = *address;
}

void list_database(Connection *conn) {
    for (int i=0; i < MAX_ROWS; i++) {
        Address *addr = &conn->db->rows[i];
        if (addr->set) 
            print_address(addr);
    }

}

int main(int argc, char *argv[]) {

    if (argc < 3)
        die("USAGE: database <dbfile> <action> [action params]", NULL);

    char *filename = argv[1];
    char action = argv[2][0];
    Connection *conn = open_database(filename, action);
    int id = 0;

    if (argc > 3) id = atoi(argv[3]);
    if (id >= MAX_ROWS) die("Too many records", NULL);

    switch (action) {
        case 'c':
            printf("create database\n");
            create_database(conn);
            write_database(conn);
            break;

        case 'g':
            if (argc != 4) die("need to get a row", NULL);

            get_database(conn, id);
            break;

        case 's':
            if (argc != 6) die("Need id, name, email to set", NULL);
            printf("set db row %d\n", id);
            set_database(conn, id, argv[4], argv[5]);
            write_database(conn);
            break;

        case 'd':
            if (argc != 4) die("Need id to delete", NULL);

            delete_database(conn, id);
            write_database(conn);
            break;

        case 'l':
            printf("list db\n");
            list_database(conn);
            break;

        default:
            die("Invalid action: c=create, g=get, s=set, d=del, l=list", NULL);

    }

    close_database(conn);

    return 0;
}