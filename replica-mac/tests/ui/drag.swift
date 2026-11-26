// Arrastre sintético del ratón para las pruebas de interfaz.
// uso: drag x1 y1 x2 y2 [pasos]   (coordenadas globales de pantalla)
import Cocoa

let args = CommandLine.arguments
guard args.count >= 5,
      let x1 = Double(args[1]), let y1 = Double(args[2]),
      let x2 = Double(args[3]), let y2 = Double(args[4]) else {
  FileHandle.standardError.write("uso: drag x1 y1 x2 y2 [pasos]\n".data(using: .utf8)!)
  exit(2)
}
let steps = max(1, Int(args.count > 5 ? args[5] : "12") ?? 12)

func post(_ type: CGEventType, _ p: CGPoint) {
  CGEvent(mouseEventSource: nil, mouseType: type, mouseCursorPosition: p,
          mouseButton: .left)?.post(tap: .cghidEventTap)
}

// Un respiro al llegar y entre muestras: el motor necesita ver el trazo como
// gesto continuo y la app recibir el evento de bajada antes del primer arrastre.
post(.mouseMoved, CGPoint(x: x1, y: y1))
usleep(60_000)
post(.leftMouseDown, CGPoint(x: x1, y: y1))
usleep(40_000)
for i in 1...steps {
  let t = Double(i) / Double(steps)
  post(.leftMouseDragged, CGPoint(x: x1 + (x2 - x1) * t, y: y1 + (y2 - y1) * t))
  usleep(20_000)
}
usleep(20_000)
post(.leftMouseUp, CGPoint(x: x2, y: y2))
