import 'dart:math';

import 'package:flutter/material.dart';
import 'package:mqtt_client/mqtt_client.dart';
import 'package:mqtt_client/mqtt_server_client.dart';

class HomeScreen extends StatefulWidget {
  const HomeScreen({super.key});

  @override
  State<HomeScreen> createState() => _HomeScreenState();
}

class _HomeScreenState extends State<HomeScreen> {
  bool state = true;

  MqttServerClient? client;

  void connectMqtt() async{

    String randomId = 'flutter_thun_' + Random().nextInt(1000).toString();


    client = MqttServerClient('broker.emqx.io', randomId);
    client!.port = 1883;

    try {
      print('Đang kết nối ra broker.emqx.io');
      await client!.connect();
    } catch (e) {
      print(e);
    }

  }

  @override
  void initState() {
    connectMqtt();
    super.initState();
  }

  void sendCommand (String message)
  {
    if (client != null && client!.connectionStatus!.state == MqttConnectionState.connected)
    {
      final builder = MqttClientPayloadBuilder();
      builder.addString(message);
      client!.publishMessage('project_iot_1/esp32/led', MqttQos.atLeastOnce, builder.payload!);
      print('Da gui message');
    }
    else {
      print('Gui that bai');
    }
  }
  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: Colors.black,
      appBar: AppBar(
        title: Text('Controller'),
        centerTitle: true,
        backgroundColor: Colors.black,
        foregroundColor: Colors.white,
      ),
      body: Center(
        child: InkWell(
          onTap:  (){
            setState(() {
              state = !state;
              sendCommand(state?'OFF':'ON');
            });
          },
          child: Image.asset(
              height: 300, state?'assets/images/off.png':'assets/images/on.png'),
        ),
      ),
    );
  }
}
