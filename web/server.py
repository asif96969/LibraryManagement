"""Local-only HTTP adapter for the C++ Library Management application."""
import argparse
import json
from pathlib import Path
import subprocess
import threading
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

ROOT = Path(__file__).resolve().parent
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--exe', required=True, help='Path to compiled library_web executable')
parser.add_argument('--port', type=int, default=8765)
args = parser.parse_args()
backend = subprocess.Popen([str(Path(args.exe).resolve())], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, encoding='ascii', bufsize=1)
lock = threading.Lock()

def call(data):
    op = data.get('op')
    if op not in ('add', 'list', 'title', 'id', 'borrow', 'return'):
        raise ValueError('Unknown operation.')
    cmd = op
    if op in ('add', 'borrow', 'return'):
        number = data.get('id')
        if type(number) is not int or not 1 <= number <= 2147483647:
            raise ValueError('Enter a positive integer book ID.')
        cmd += ' ' + str(number)
    if op in ('add', 'title', 'id'):
        value = data.get('value', '')
        if not isinstance(value, str) or len(value) > 4000:
            raise ValueError('Invalid text or text too long.')
        cmd += ' ' + value.encode('utf-8').hex()
    with lock:
        backend.stdin.write(cmd + '\n')
        backend.stdin.flush()
        ok, message, count = backend.stdout.readline().rstrip('\n').split('\t')
        books = []
        for _ in range(int(count)):
            book_id, borrowed, title = backend.stdout.readline().rstrip('\n').split('\t')
            books.append(dict(id=int(book_id), borrowed=borrowed == '1', title=bytes.fromhex(title).decode('utf-8')))
    return dict(ok=ok == '1', message=bytes.fromhex(message).decode('utf-8'), books=books)

class Handler(BaseHTTPRequestHandler):
    def send_data(self, status, content, mime):
        self.send_response(status)
        self.send_header('Content-Type', mime)
        self.send_header('Content-Length', str(len(content)))
        self.send_header('Cache-Control', 'no-store')
        self.send_header('X-Content-Type-Options', 'nosniff')
        self.end_headers()
        self.wfile.write(content)
    def do_GET(self):
        if self.path in ('/', '/index.html'):
            self.send_data(200, (ROOT / 'index.html').read_bytes(), 'text/html; charset=utf-8')
        else:
            self.send_error(404)
    def do_POST(self):
        if self.path != '/api/books':
            self.send_error(404); return
        if self.headers.get('Origin') not in (None, f'http://127.0.0.1:{args.port}', f'http://localhost:{args.port}') or self.headers.get_content_type() != 'application/json':
            self.send_error(403); return
        try:
            length = int(self.headers.get('Content-Length', '0'))
            if not 0 < length <= 65536: raise ValueError('Invalid request length.')
            data = json.loads(self.rfile.read(length))
            if not isinstance(data, dict): raise ValueError('Invalid request.')
            result = call(data)
            status = 200
        except (ValueError, TypeError) as exc:
            result, status = dict(ok=False, message=str(exc)), 400
        except (OSError, EOFError):
            result, status = dict(ok=False, message='C++ backend unavailable.'), 503
        self.send_data(status, json.dumps(result).encode('utf-8'), 'application/json; charset=utf-8')

try:
    with ThreadingHTTPServer(('127.0.0.1', args.port), Handler) as server:
        print(f'Open http://127.0.0.1:{args.port} in your browser. Ctrl+C to stop.', flush=True)
        server.serve_forever()
except KeyboardInterrupt:
    pass
finally:
    backend.terminate()
    backend.wait()
