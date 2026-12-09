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

func handleConnection(conn net.Conn) {
	defer conn.Close()

	// this is basically "io.Copy" internal loop, but we add logging for seeing the 32kb gets written each chunk for TCP
	start := time.Now()
	buf := make([]byte, 32*1024)
	total, chunks := 0, 0

	for {
		n, err := conn.Read(buf)
		if n > 0 {
			readAt := time.Since(start)
			if _, werr := conn.Write(buf[:n]); werr != nil {
				fmt.Println("write failed:", werr)
				return
			}
			chunks++
			total += n
			fmt.Printf("chunk #%-4d recv %6d B at %8.3fms | sent back at %8.3fms | total %d\n",
				chunks, n, ms(readAt), ms(time.Since(start)), total)
		}
		if err != nil {
			if err != io.EOF {
				fmt.Println("read failed:", err)
			}
			fmt.Printf("done: %d bytes in %d chunks, %.3fms\n", total, chunks, ms(time.Since(start)))
			return
		}
	}
}
