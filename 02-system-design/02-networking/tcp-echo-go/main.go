package main

import (
	"fmt"
	"io"
	"net"
	"os"
	"time"
)

func main() {
	// go run main.go 9000 (will use args)
	if len(os.Args) < 2 {
		fmt.Println("Usage: go run main.go <port>")
		os.Exit(1)
	}

	port := fmt.Sprintf(":%s", os.Args[1])

	// This basically just open a socket to the virtual port we define or call the program with
	listener, err := net.Listen("tcp", port)
	if err != nil {
		fmt.Println("Failed to create listener, err", err)
		os.Exit(1)
	}
	defer listener.Close()

	fmt.Printf("Listening on %s\n", listener.Addr())

	for {
		// blocks and waits until client connect
		conn, err := listener.Accept()
		if err != nil {
			fmt.Println("Failed to accept connection, err : ", err)
			continue
		}

		// each time a connection got in, we handle it in a goroutine
		go handleConnection(conn)
	}
}

func ms(d time.Duration) float64 {
	return float64(d.Microseconds()) / 1000
}

type loggingWriter struct {
	conn  net.Conn
	start time.Time
}

func (w loggingWriter) Write(p []byte) (int, error) {
	fmt.Printf("%8.3fms sending back %d bytes\n", ms(time.Since(w.start)), len(p))

	return w.conn.Write(p)
}

func handleConnection(conn net.Conn) {
	defer conn.Close()

	writer := loggingWriter{
		conn:  conn,
		start: time.Now(),
	}

	io.Copy(writer, conn)
}
