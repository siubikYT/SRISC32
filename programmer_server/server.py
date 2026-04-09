import sys
from http.server import BaseHTTPRequestHandler, HTTPServer
from urllib.parse import parse_qs
import json

PORT = 3000  # Change if needed

if len(sys.argv) != 2:
    print(f"Usage: {sys.argv[0]} <binary_file>")
    sys.exit(1)

BINARY_FILE = sys.argv[1]

# Load binary data once at startup and sanitize
try:
    with open(BINARY_FILE, "r") as f:
        raw_data = f.read()
    BINARY_DATA = ''.join(c for c in raw_data if c in '01')
    print(f"Loaded binary data: {len(BINARY_DATA)} bits")
except FileNotFoundError:
    print(f"File not found: {BINARY_FILE}")
    sys.exit(1)


class Handler(BaseHTTPRequestHandler):
    def do_POST(self):
        # Read raw POST body
        content_length = int(self.headers.get('Content-Length', 0))
        raw_body = self.rfile.read(content_length).decode().strip()
        print(f"[DEBUG] Raw POST body: {raw_body}")

        # Parse form-encoded input: value=00000001
        form = parse_qs(raw_body)
        try:
            post_value_str = form.get("value", [None])[0]
            if post_value_str is None:
                raise ValueError("Missing 'value'")
            post_value = int(post_value_str, 2)  # convert binary string to integer
            print(f"[DEBUG] Parsed binary string 'value': {post_value_str} -> {post_value}")
        except Exception as e:
            print(f"[DEBUG] Form parsing error: {e}")
            self.send_error(400, "POST body must contain 'value' as binary string")
            return

        # Read X-Offset header
        x_offset = self.headers.get("X-Offset")
        print(f"[DEBUG] X-Offset header: {x_offset}")
        if x_offset is None:
            self.send_error(400, "Missing X-Offset header")
            return
        try:
            x_offset = int(x_offset)
        except ValueError as e:
            print(f"[DEBUG] X-Offset conversion error: {e}")
            self.send_error(400, "X-Offset must be an integer")
            return

        # Calculate bit index
        bit_index = (post_value * 64) + (x_offset * 8)
        print(f"[DEBUG] Calculated bit index: {bit_index}")

        # Get 8-bit chunk, handle out-of-range or partial chunks
        if bit_index >= len(BINARY_DATA):
            chunk = "00000000"
            print(f"[DEBUG] Bit index out of range, returning zeros")
        else:
            chunk = BINARY_DATA[bit_index:min(bit_index + 8, len(BINARY_DATA))]
            if len(chunk) < 8:
                chunk = chunk.ljust(8, "0")
            print(f"[DEBUG] Chunk returned: {chunk}")

        # Return JSON response
        response = {"value": chunk}
        response_bytes = json.dumps(response).encode()

        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(response_bytes)))
        self.end_headers()
        self.wfile.write(response_bytes)

    def do_GET(self):
        self.send_error(405, "Only POST allowed")


if __name__ == "__main__":
    server = HTTPServer(("0.0.0.0", PORT), Handler)
    print(f"Server running on port {PORT}, using file: {BINARY_FILE}")
    server.serve_forever()
