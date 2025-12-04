#!/usr/bin/env python3
import random
import socket
import threading
import struct
import math

from _socket import inet_ntop

# Server configuration
HOST = '192.168.0.15'  # Listen on all available network interfaces
PORT = 4302  # Port number
gameServers = []  # List to store game servers
gameClients = []  # List to store connected clients
# interact locations : meeting(start game), task 1, task 2
taskCount = 2
interactPointCount = 3
interactLocationX = [27, 1.5, 43.5]
interactLocationY = [32, 23, 60]
spawnLocationX = [8.0, 13.0, 26.0, 40.0, 43.0]
spawnLocationY = [16.0, 44.0, 50.0, 17.0, 45.0]


#################### Class Player
class Player:
    def __init__(self, name, x, y, action):
        self.name = name
        self.x = x
        self.y = y
        self.action = action

    def update(self, x, y):
        self.x = x
        self.y = y
        self.action = 0


#################### Class GameClient
class GameClient:
    def __init__(self, client_socket, address, playerInfo):
        self.socket = client_socket
        self.address = address
        self.__bInGame = False
        self.__identity = -1
        self.__playerInfo = playerInfo

    def IsInGame(self):
        return self.__bInGame

    def UpdateInGame(self):
        self.__bInGame = not self.__bInGame
        return

    def GetIdentity(self):
        return self.__identity

    def SetIdentity(self, newIdentity):
        self.__identity = newIdentity
        return

    def ClearIdentity(self):
        self.__identity = -1
        return

    def GetInfo(self):
        return self.__playerInfo

    def UpdateInfo(self, playerInfo):
        self.__playerInfo = playerInfo
        return

    def UpdatePosition(self, x, y):
        self.__playerInfo.update(x, y)
        return


#################### Class Game Server
class GameServer:
    def __init__(self, address, name, client):
        self.address = address
        self.name = name
        self.__bInGame = False
        self.__gameClients = [client]
        self.__playerCount = 1
        self.__creatureCount = 999
        self.__imposterCount = 999
        self.__taskNeedToFinished = 999
        self.__running = True
        self.StartUpdateLoop()

    def IsInGame(self):
        return self.__bInGame

    def IsFull(self):
        return self.__playerCount >= 5  # currently only support 5 players

    def CheckClient(self, client):
        for gameClient in self.__gameClients:  # loop through all clients
            if gameClient.address == client.address:
                return True
        return False

    def GetClientIndex(self, client):
        i = 0
        for gameClient in self.__gameClients:  # loop through all clients
            if gameClient.address == client.address:
                return i
            else:
                i += 1

        return -1  # out of range , client not in this server

    def AddClient(self, client):
        self.__gameClients.append(client)
        self.__playerCount += 1
        return

    def RemoveClient(self, client):
        for gameClient in self.__gameClients:  # loop through all clients
            if gameClient.address == client.address:
                self.__gameClients.remove(gameClient)
                self.__playerCount -= 1
                break

        if self.__playerCount <= 0:  # no player left in server
            print(f"[S] Server with ip {self.address} is empty , deleted")
            self.__running = False
            for i in range(len(gameServers)):
                if gameServers[i].address == self.address:
                    gameServers.pop(i)
                    break
        else:  # still player in server , shift owner
            self.address = self.__gameClients[0].address
            self.name = self.__gameClients[0].GetInfo().name

            return

    def UpdateClient(self, client):
        self.__gameClients[self.GetClientIndex(client)] = client
        return

    def BoardCast(self, message):
        for gameClient in self.__gameClients:
            try:
                gameClient.socket.send(message)
            except Exception:
                print(f"[E] Failed to send broadcast message to {gameClient.address}")

        return

    def GetInfo(self, address):  # encode other players' information except address client
        message = bytearray()
        message.extend((self.__playerCount - 1).to_bytes(1, 'big'))  # numb of other player

        for gameClient in self.__gameClients:  # loop through all player clients
            if gameClient.address != address:  # skip target player info
                message.extend(encodePlayer(gameClient.GetInfo()))

        return message

    def StartGame(self):
        self.__bInGame = True
        identityLeft = [0, 2, 3, 4, 5]
        locationXLeft = spawnLocationX
        locationYLeft = spawnLocationY
        playerAssigned = 0

        if self.__playerCount >= 7:  # more than 7 players (not implemented)
            print(f"    [G] Server with ip {self.address} have {self.__playerCount} players , 2 imposters")
            self.__imposterCount = 2
            self.__creatureCount = self.__playerCount - 2

        elif self.__playerCount >= 4:  # 4 players or more - only one imposter
            print(f"    [G] Server with ip {self.address} have {self.__playerCount} players , 1 imposter")
            self.__imposterCount = 1
            self.__creatureCount = self.__playerCount - 1

            # assign an imposter to a random player and assign spawn location
            playerAssigned = 1
            tempClientIndex = random.randint(0, len(self.__gameClients) - 1)
            tempSpawnLocationIndex = random.randint(0, len(locationXLeft) - 1)
            self.__gameClients[tempClientIndex].SetIdentity(identityLeft.pop(0))
            self.__gameClients[tempClientIndex].UpdatePosition(locationXLeft[tempSpawnLocationIndex],
                                                               locationYLeft[tempSpawnLocationIndex])
            self.__gameClients[tempClientIndex].socket.send(encodeGameStartMessage(0,
                locationXLeft.pop(tempSpawnLocationIndex), locationYLeft.pop(tempSpawnLocationIndex)))

        else:  # less than 4 player - no imposter because too hard to win
            print(f"    [G] Server with ip {self.address} have {self.__playerCount} players , no imposter")
            self.__creatureCount = self.__playerCount
            identityLeft.remove(0)

        self.__taskNeedToFinished = self.__creatureCount * taskCount  # set number of task need to be finish to win game

        while playerAssigned < self.__playerCount:  # assign identity to players
            # get player until with no identity
            tempClientIndex = random.randint(0, len(self.__gameClients) - 1)
            while self.__gameClients[tempClientIndex].GetIdentity() != -1:
                tempClientIndex = random.randint(0, len(self.__gameClients) - 1)

            # get an unused spawn location
            tempSpawnLocationIndex = random.randint(0, len(locationXLeft) - 1)

            # assign identity and spawn location
            tempIdentity = identityLeft.pop(random.randint(0, len(identityLeft) - 1))  # get random identity
            self.__gameClients[tempClientIndex].SetIdentity(tempIdentity)
            self.__gameClients[tempClientIndex].UpdatePosition(locationXLeft[tempSpawnLocationIndex],
                                                               locationYLeft[tempSpawnLocationIndex])
            self.__gameClients[tempClientIndex].socket.send(encodeGameStartMessage(tempIdentity,
                locationXLeft.pop(tempSpawnLocationIndex), locationYLeft.pop(tempSpawnLocationIndex)))
            playerAssigned += 1

        print(f"    [G] Server with ip {self.address} start game")
        return

    def UpdateGame(self):
        if self.__creatureCount <= 0:  # no creature left , imposter win
            print(f"    [G] Server with ip {self.address} end game , imposter win")
            message = bytearray()
            message.extend((127).to_bytes(1, 'big'))
            message.extend((2).to_bytes(1, 'big'))
            self.BoardCast(message)
            self.StopUpdateLoop()
            return
        elif self.__taskNeedToFinished <= 0:  # tasks finished
            print(f"    [G] Server with ip {self.address} end game , creatures win")
            message = bytearray()
            message.extend((127).to_bytes(1, 'big'))
            message.extend((1).to_bytes(1, 'big'))
            self.BoardCast(message)
            self.StopUpdateLoop()
            return
        else:
            for gameClient in self.__gameClients:  # loop through player
                tempMessage = bytearray()

                match gameClient.GetInfo().action:  # check player actions
                    case 1:  # interaction
                        print(f"    [G] Player from {gameClient.address} try to interact")
                        thisInfo = gameClient.GetInfo()

                        for client in self.__gameClients:  # loop through player again
                            playerInfo = client.GetInfo()

                            if (client != gameClient) and (playerInfo.action == 3):  # not self and dead
                                if isReachable(thisInfo.x, thisInfo.y, playerInfo.x, playerInfo.y):
                                    print(f"    [G] Player from {gameClient.address} interact with a dead body at {playerInfo.x}, {playerInfo.y}")
                                    tempMessage.extend((126).to_bytes(1, 'big'))  # 126 - player body found
                                    self.BoardCast(tempMessage)
                                    break

                        if tempMessage == bytearray():  # message empty , not report dead body
                            for i in range(interactPointCount):  # check interaction points
                                if isReachable(thisInfo.x, thisInfo.y, interactLocationX[i], interactLocationY[i]):
                                    if i == 0:  # center button press , meeting or start game
                                        if not self.__bInGame:  # not in game , start game
                                            if gameClient.address == self.address:
                                                self.StartGame()
                                        else:  # already in game , button pressed meeting
                                            print(f"    [G] Player from {gameClient.address} interact with center button")
                                            tempMessage.extend((125).to_bytes(1, 'big'))  # 125 - center button pressed
                                            self.BoardCast(tempMessage)
                                            break

                                    else:  # task interaction point
                                        print(f"    [G] Player from {gameClient.address} start a task at {thisInfo.x}, {thisInfo.y}")
                                        tempMessage.extend((123).to_bytes(1, 'big'))  # 123 - start task
                                        self.BoardCast(tempMessage)
                                        break

                    case 2:  # skill
                        print(f"    [G] Player from {gameClient.address} try to cast skill")
                        match gameClient.GetIdentity():  # check player identity - skill
                            case 0:  # Sesame Cake - kill creature(s) in range
                                print(f"    [G] Player from {gameClient.address} casted skill 0")
                                thisInfo = gameClient.GetInfo()
                                tempMessage.extend((119).to_bytes(1, 'big'))  # 119 - player dead

                                for client in self.__gameClients:  # loop through player again
                                    if client != gameClient:  # not self
                                        playerInfo = client.GetInfo()

                                        if isReachable(thisInfo.x, thisInfo.y, playerInfo.x, playerInfo.y):
                                            client.socket.send(tempMessage)  # send message

                                            tempMessage2 = bytearray()
                                            match client.GetIdentity():  # check player identity - passive skill
                                                case 2:  # Pure Sugar Child - Immobilized the killer creature for 10s
                                                    print(f"    [G] Pure Sugar Child dead , apply to {gameClient.address}")
                                                    tempMessage2.extend((120).to_bytes(1, 'big'))  # 120 - apply skill with ID n
                                                    tempMessage2.extend((2).to_bytes(1, 'big'))  # skill id
                                                    gameClient.socket.send(tempMessage)  # send message
                                                    break
                                                case 4:  # Lucky Snack - roll 4 int out of 4 , win if same
                                                    tempInt = random.randint(1, 4)
                                                    tempInt2 = random.randint(1, 4)
                                                    print(f"    [G] Lucky Snack dead , 1 : {tempInt}")
                                                    print(f"    [G] Lucky Snack roll , 2 : {tempInt2} , continue")
                                                    if tempInt == tempInt2:
                                                        print(f"    [G] Lucky Snack roll , 2 : {tempInt2} , continue")
                                                        tempInt2 = random.randint(1, 4)
                                                        if tempInt == tempInt2:
                                                            print(f"    [G] Lucky Snack roll , 3 : {tempInt2} , continue")
                                                            tempInt2 = random.randint(1, 4)
                                                            if tempInt == tempInt2:
                                                                print(f"    [G] Lucky Snack roll , 4 : {tempInt2} , WIN !")
                                                                tempMessage2.extend((127).to_bytes(1, 'big'))
                                                                tempMessage2.extend((1).to_bytes(1, 'big'))
                                                                self.BoardCast(tempMessage2)
                                                                self.StopUpdateLoop()
                                                                break
                                                            else:
                                                                print(
                                                                    f"    [G] Lucky Snack roll , 4 : {tempInt} , failed")
                                                                break
                                                        else:
                                                            print(f"    [G] Lucky Snack roll , 3 : {tempInt} , failed")
                                                            break
                                                    else:
                                                        print(f"    [G] Lucky Snack roll , 2 : {tempInt} , failed")
                                                        break

                                                case _:  # active skill or unknown id
                                                    pass

                                break

                            case 1:  # Troublemaker
                                print("    [E] invalid identity Troublemaker")
                                break

                            case 3:  # Wisteria Cake - Skip a random task
                                print(f"    [G] Player from {gameClient.address} casted skill 3")
                                tempMessage.extend((121).to_bytes(1, 'big'))  # 121 - skill used
                                self.__taskNeedToFinished -= 1
                                gameClient.socket.send(tempMessage)  # send message
                                break

                            case 5:  # Shader Cake - Immobilized the nearest creature for 4s
                                tempDistance = 999
                                tempClient = gameClient
                                thisInfo = gameClient.GetInfo()

                                for client in self.__gameClients:  # loop through player again
                                    if client != gameClient:  # not self
                                        playerInfo = client.GetInfo()
                                        newDistance = getDistance(thisInfo.x, thisInfo.y, playerInfo.x, playerInfo.y)

                                        if newDistance < tempDistance:  # compare distances and get shortest
                                            tempDistance = newDistance
                                            tempClient = client

                                if tempDistance <= 10:  # longest skill range 10 blocks
                                    print(f"    [G] Player from {gameClient.address} casted skill 5")
                                    tempMessage.extend((120).to_bytes(1, 'big'))  # 120 - apply skill with ID n
                                    tempMessage.extend((5).to_bytes(1, 'big'))  # skill id
                                    tempClient.socket.send(tempMessage)  # send message

                                    tempMessage = bytearray()  # clear the message
                                    tempMessage.extend((121).to_bytes(1, 'big'))  # 121 - skill used
                                    gameClient.socket.send(tempMessage)  # send message
                                break

                            case 7:  # Trash Cake - ?
                                print("    [E] invalid identity Trash Cake")
                                break

                            case _:  # passive skill or unknown id
                                pass

                    case _:  # None or Dead
                        pass

                try:
                    tempMessage = self.GetInfo(gameClient.address)

                    gameClient.socket.send(tempMessage)  # send other player info
                except socket.error as e:
                    print(f"    [E] Failed to send player info message to {gameClient.address} with socket exception: {e}")
                except Exception:
                    print(f"    [E] Failed to send player info message to {gameClient.address}")
            return

    def FinishATask(self):
        self.__taskNeedToFinished -= 1
        return

    def EndGame(self):
        self.__creatureCount = 999
        self.__imposterCount = 999
        self.__taskNeedToFinished = 999

        for gameClient in self.__gameClients:
            gameClient.UpdateInGame()
            gameClient.SetIdentity(-1)
        return

    def StartUpdateLoop(self):
        self.__running = True

        def update_task():
            if getattr(self, '_GameServer__running', False):
                self.UpdateGame()
                threading.Timer(1.0 / 60, update_task).start()

        update_task()

    def StopUpdateLoop(self):
        self.EndGame()
        self.__running = False
        return


#################### Handling clients' messages
def handle_client(client_socket, address):
    """Handles incoming messages from a client and broadcasts them to others."""
    print(f"[+] New connection from {address}")
    ownClient = GameClient(client_socket, address, Player("None", -1.0, -1.0, 1))

    try:
        while True:
            message = client_socket.recv(1024)
            if not message:
                break

            if not ownClient.IsInGame():  # player at menu
                # Check message
                if message[0] == 127:  # 127 - request server list
                    if len(message) != 1:  # new client , get player info
                        ownClient.UpdateInfo(decodePlayer(message[1:]))  # get player info
                        gameClients.append(ownClient)  # update player in to list

                    print(f"[S] Player from {address} request for server list")
                    client_socket.send(encodeServer(gameServers))

                elif message[0] == 126:  # 126 - request to create new server
                    ownClient.UpdateInfo(decodePlayer(message[1:]))  # get player info
                    gameClients.append(ownClient)  # update player in to list
                    gameServers.append(GameServer(address, ownClient.GetInfo().name, ownClient))  # create new server
                    print(f"[S] Player from {address} start a game server")

                elif message[0] == 125:  # 125 - request to join server
                    ip_bytes, port = struct.unpack('!4sH', message[1:])  # unpack message
                    tempAddress = (inet_ntop(socket.AF_INET, ip_bytes), port)  # combine server address
                    print(f"[S] Server address received {tempAddress}")

                    for gameServer in gameServers:  # search in servers
                        if gameServer.address == tempAddress:  # server found
                            print(f"[S] Player from {address} request to join server {gameServer.address}")

                            if not gameServer.IsInGame():  # check if server is not in game
                                gameServer.AddClient(ownClient)  # add player in to server
                                print(f"[S] Player from {address} joined server {gameServer.address}")
                                client_socket.send((127).to_bytes(1, 'big'))  # 127 - join server confirm

                            else:  # server already in game , can not join
                                print("[S] Failed to join the server because the game has started")
                                client_socket.send((126).to_bytes(1, 'big'))  # 126 - join server failed
                            break

                elif message[0] == 124:  # 124 - request to exit server
                    for gameServer in gameServers:  # search in servers
                        if gameServer.CheckClient(ownClient):  # check if the player in server
                            gameServer.RemoveClient(ownClient)
                            print(f"[S] Player from {address} leave server {gameServer.address}")
                            break

                elif message[0] == 123:  # 123 - start game confirm
                    ownClient.UpdateInGame()

                else:  # else - receive player info
                    try:
                        ownClient.UpdateInfo(decodePlayer(message))
                    except Exception:  # error message if unknown message received
                        print(f"[E] Failed to decode message from {address}")

            else:  # player in lobby or game
                # Check message
                if message[0] == 127:  # 127 - player finished a task
                    for gameServer in gameServers:  # search in servers
                        if gameServer.CheckClient(ownClient):  # check if the player in server
                            print(f"[S] Player from {address} finished a task")
                            gameServer.FinishATask()
                            client_socket.send((122).to_bytes(1, 'big'))  # 122 - finish task confirm

                else:  # else - receive player info
                    try:
                        ownClient.UpdateInfo(decodePlayer(message))
                    except Exception:  # error message if unknown message received
                        print(f"[E] Failed to decode message from {address}")


    except ConnectionResetError:
        print(f"[-] Connection lost from {address}")

    finally:
        print(f"[-] Player from {address} disconnected")

        for gameServer in gameServers:  # remove client in server
            if gameServer.CheckClient(ownClient):
                gameServer.RemoveClient(ownClient)
                break

        for gameClient in gameClients:  # remove client in list
            if gameClient.address == address:
                gameClients.remove(gameClient)
                del gameClient
                break
        client_socket.close()  # close socket


#################### Start server
def start_server():
    """Starts the TCP server and listens for new connections."""
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.bind((HOST, PORT))
    server.listen(100)
    print(f"[*] Server listening on {HOST}:{PORT}")
    while True:
        client_socket, address = server.accept()
        client_thread = threading.Thread(target=handle_client, args=(client_socket, address))
        client_thread.start()


#################### Maths Functions
def getDistance(x1, y1, x2, y2):  # get straight line distance
    return math.sqrt((x1 - x2) ** 2 + (y1 - y2) ** 2)


def isNearby(x1, y1, x2, y2):  # check if two points is nearby (in 3 * 3 block)
    x = x1 - x2
    y = y1 - y2
    return (-1.5 <= x <= 1.5) and (-1.5 <= y <= 1.5)


def isReachable(x1, y1, x2, y2):  # check if the target is reachable (in 1.5 distance)
    if isNearby(x1, y1, x2, y2):
        return getDistance(x1, y1, x2, y2) <= 1.5
    return False


#################### Encoding and Decoding
def encodeServer(gameServers):
    message = bytearray()
    count = 0
    tempMessage = bytearray()

    for server in gameServers:
        if not server.IsInGame():
            count += 1
            ip = server.address[0]
            port = server.address[1]
            tempMessage.extend(len(server.name).to_bytes(1, 'big'))
            tempMessage.extend(socket.inet_aton(ip))
            tempMessage.extend(struct.pack('>H', port))
            tempMessage.extend(server.name.encode('utf-8'))

    message.extend(count.to_bytes(1, 'big'))
    message.extend(tempMessage)
    print(f"[S] {count} server data sent")

    return message


def encodeGameStartMessage(identity, x, y):
    message = bytearray()

    message.extend((127).to_bytes(1, 'big'))
    message.extend(identity.to_bytes(1, 'big'))
    message.extend(struct.pack('>f', x))
    message.extend(struct.pack('>f', y))

    return message


def encodePlayer(player):  # encode Player to binary message
    message = bytearray()

    message.extend(len(player.name).to_bytes(1, 'big'))
    message.extend(player.name.encode('utf-8'))
    message.extend(struct.pack('>f', player.x))
    message.extend(struct.pack('>f', player.y))
    message.extend(player.action.to_bytes(1, 'big'))

    return message


def decodePlayer(message):  # decode binary message to Player
    nameSize = message[0]
    name = message[1:nameSize + 1].decode('utf-8')
    x = struct.unpack('>f', message[nameSize + 1:nameSize + 5])
    x = x[0]
    y = struct.unpack('>f', message[nameSize + 5:nameSize + 9])
    y = y[0]
    action = message[nameSize + 9]

    return Player(name, x, y, action)


if __name__ == "__main__":
    start_server()
