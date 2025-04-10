import React, { useState } from 'react';
import { View, Text, StyleSheet, TouchableOpacity } from 'react-native';
import Icon from 'react-native-vector-icons/MaterialCommunityIcons';
import MapView, { Marker } from 'react-native-maps';
import RideMetrics from '../components/RideMetrics';

const RideScreen = () => {
  const [isRiding, setIsRiding] = useState(false);
  const [elapsedTime, setElapsedTime] = useState(0);

  const toggleRide = () => {
    setIsRiding(!isRiding);
  };

  return (
    <View style={styles.container}>
      <View style={styles.header}>
        <Text style={styles.headerTitle}>Current Ride</Text>
      </View>

      <MapView
        style={styles.map}
        initialRegion={{
          latitude: 37.78825,
          longitude: -122.4324,
          latitudeDelta: 0.0922,
          longitudeDelta: 0.0421,
        }}
      >
        <Marker
          coordinate={{ latitude: 37.78825, longitude: -122.4324 }}
          title="Your location"
        />
      </MapView>

      <View style={styles.rideInfoContainer}>
        <RideMetrics 
          distance={isRiding ? "5.2" : "0.0"} 
          duration={elapsedTime} 
          speed={isRiding ? "24" : "0"} 
        />

        <View style={styles.buttonContainer}>
          <TouchableOpacity 
            style={[styles.rideButton, isRiding ? styles.endButton : styles.startButton]} 
            onPress={toggleRide}
          >
            <Icon name={isRiding ? "stop-circle" : "play-circle"} size={30} color="white" />
            <Text style={styles.buttonText}>
              {isRiding ? "End Ride" : "Start Ride"}
            </Text>
          </TouchableOpacity>
        </View>
      </View>
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: '#f5f6fa',
  },
  header: {
    paddingHorizontal: 20,
    paddingTop: 50,
    paddingBottom: 20,
    backgroundColor: '#fff',
  },
  headerTitle: {
    fontSize: 24,
    fontWeight: 'bold',
    color: '#2c3e50',
  },
  map: {
    flex: 1,
  },
  rideInfoContainer: {
    backgroundColor: 'white',
    borderTopLeftRadius: 20,
    borderTopRightRadius: 20,
    padding: 20,
    shadowColor: '#000',
    shadowOffset: { width: 0, height: -2 },
    shadowOpacity: 0.1,
    shadowRadius: 4,
    elevation: 4,
  },
  buttonContainer: {
    alignItems: 'center',
    marginTop: 20,
    marginBottom: 10,
  },
  rideButton: {
    flexDirection: 'row',
    alignItems: 'center',
    justifyContent: 'center',
    borderRadius: 30,
    paddingVertical: 12,
    paddingHorizontal: 40,
    marginBottom: 20,
  },
  startButton: {
    backgroundColor: '#2ecc71',
  },
  endButton: {
    backgroundColor: '#e74c3c',
  },
  buttonText: {
    color: 'white',
    fontSize: 18,
    fontWeight: 'bold',
    marginLeft: 8,
  },
});

export default RideScreen;
