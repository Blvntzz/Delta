import Foundation

final class MultiplayerSync: NSObject, URLSessionWebSocketDelegate {
    static let shared = MultiplayerSync()
    private var webSocketTask: URLSessionWebSocketTask?
    private let serverURL = URL(string: "wss://bb2-coop-server.onrender.com")!

    var remoteMapId: UInt16 = 0
    var remoteX: UInt16 = 0xFFFF
    var remoteY: UInt16 = 0xFFFF
    var remoteDir: UInt8 = 1

    func connect() {
        let session = URLSession(configuration: .default, delegate: self, delegateQueue: OperationQueue())
        webSocketTask = session.webSocketTask(with: serverURL)
        webSocketTask?.resume()
        receiveLoop()
    }

    func sendState(mapId: UInt16, x: UInt16, y: UInt16, dir: UInt8) {
        let payload = "\(mapId),\(x),\(y),\(dir)"
        webSocketTask?.send(.string(payload)) { _ in }
    }

    private func receiveLoop() {
        webSocketTask?.receive { [weak self] result in
            if case .success(.string(let text)) = result {
                let parts = text.split(separator: ",").compactMap { UInt16($0) }
                if parts.count == 4 {
                    self?.remoteMapId = parts[0]
                    self?.remoteX = parts[1]
                    self?.remoteY = parts[2]
                    self?.remoteDir = UInt8(parts[3])
                }
            }
            self?.receiveLoop()
        }
    }
}
