"""Servidor de pruebas exclusivamente local; no es un servicio de produccion."""
from http.server import BaseHTTPRequestHandler, HTTPServer
import json

class Servidor(BaseHTTPRequestHandler):
    def responder(self, codigo, datos):
        cuerpo = json.dumps(datos).encode('utf-8')
        self.send_response(codigo)
        self.send_header('Content-Type', 'application/json')
        self.send_header('Content-Length', str(len(cuerpo)))
        self.end_headers()
        self.wfile.write(cuerpo)

    def do_GET(self):
        if self.path == '/api/config':
            self.responder(200, {'minimo': 20, 'maximo': 90, 'simulacion': True})
        else:
            self.responder(404, {'error': 'ruta desconocida'})

    def do_POST(self):
        if self.path != '/api/mediciones':
            self.responder(404, {'error': 'ruta desconocida'})
            return
        try:
            n = int(self.headers.get('Content-Length', '0'))
            if not 0 < n <= 1024:
                raise ValueError('longitud')
            dato = json.loads(self.rfile.read(n))
            nivel = dato['nivel']
            bomba, modo, fallo = (dato[k] for k in ('bomba', 'automatico', 'fallo_sensor'))
            if any(type(x) is not int or x not in (0, 1) for x in (bomba, modo, fallo)):
                raise ValueError('estado')
            if fallo:
                if nivel is not None or bomba != 0:
                    raise ValueError('fallo')
            elif type(nivel) not in (int, float) or not 0 <= nivel <= 100 or (nivel >= 90 and bomba):
                raise ValueError('nivel')
        except (ValueError, KeyError, TypeError):
            self.responder(400, {'error': 'medicion invalida'})
            return
        print('Lectura recibida:', dato, flush=True)
        self.responder(201, {'recibido': True})

if __name__ == '__main__':
    with HTTPServer(('127.0.0.1', 8765), Servidor) as servidor:
        print('Servidor local: http://127.0.0.1:8765', flush=True)
        servidor.serve_forever()
