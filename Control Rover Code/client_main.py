from client import *
from client_gui_controller import *
import websocket

def main():
    """
    Main function to run the client synchronously.
    """
    uri = "ws://192.168.107.242:443"  # Change port if necessary
    
    # Create a blocking WebSocket connection
    ws = websocket.create_connection(uri)
    
    # Send initial message
    ws.send('{"status":"connected", "id":"controller", "type": "register"}')
    print("Received")

    # Setup GUI
    gui_setup()

    # Pass WebSocket to GUI loop (this function should be blocking)
    gui_loop(ws)

    # Close connection when done
    ws.close()

if __name__ == "__main__":
    main()
