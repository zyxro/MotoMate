import React from 'react';
import { View, Text, StyleSheet, ScrollView, TouchableOpacity } from 'react-native';
import Icon from 'react-native-vector-icons/MaterialCommunityIcons';
import StatusCard from '../components/StatusCard';
import HelmetStatus from '../components/HelmetStatus';

const HomeScreen = ({ navigation }) => {
  return (
    <View style={styles.container}>
      <View style={styles.header}>
        <Text style={styles.headerTitle}>MotoMate</Text>
        <TouchableOpacity onPress={() => navigation.navigate('Notifications')}>
          <Icon name="bell" size={24} color="#333" />
        </TouchableOpacity>
      </View>
      
      <ScrollView style={styles.content}>
        <HelmetStatus />
        
        <Text style={styles.sectionTitle}>Quick Stats</Text>
        <View style={styles.statsContainer}>
          <StatusCard 
            title="Battery" 
            value="85%" 
            icon="battery-70"
            color="#27ae60" 
          />
          <StatusCard 
            title="Temperature" 
            value="24°C" 
            icon="thermometer"
            color="#e74c3c" 
          />
          <StatusCard 
            title="Impact" 
            value="None" 
            icon="shield-check"
            color="#3498db" 
          />
          <StatusCard 
            title="BPM" 
            value="72" 
            icon="heart-pulse"
            color="#e74c3c" 
          />
        </View>

        <Text style={styles.sectionTitle}>Recent Rides</Text>
        <View style={styles.rideContainer}>
          <View style={styles.ride}>
            <Icon name="map-marker-path" size={24} color="#3498db" />
            <View style={styles.rideInfo}>
              <Text style={styles.rideTitle}>Morning Commute</Text>
              <Text style={styles.rideDetails}>12.5 km • 25 mins • Today</Text>
            </View>
            <Icon name="chevron-right" size={24} color="#999" />
          </View>
          
          <View style={styles.ride}>
            <Icon name="map-marker-path" size={24} color="#3498db" />
            <View style={styles.rideInfo}>
              <Text style={styles.rideTitle}>Weekend Trip</Text>
              <Text style={styles.rideDetails}>45.8 km • 1h 15m • Yesterday</Text>
            </View>
            <Icon name="chevron-right" size={24} color="#999" />
          </View>
        </View>
      </ScrollView>
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: '#f5f6fa',
  },
  header: {
    flexDirection: 'row',
    justifyContent: 'space-between',
    alignItems: 'center',
    paddingHorizontal: 20,
    paddingTop: 50,
    paddingBottom: 20,
    backgroundColor: '#fff',
  },
  headerTitle: {
    fontSize: 24,
    fontWeight: 'bold',
    color: '#3498db',
  },
  content: {
    flex: 1,
    paddingHorizontal: 20,
  },
  sectionTitle: {
    fontSize: 18,
    fontWeight: '600',
    marginTop: 25,
    marginBottom: 15,
    color: '#2c3e50',
  },
  statsContainer: {
    flexDirection: 'row',
    flexWrap: 'wrap',
    justifyContent: 'space-between',
  },
  rideContainer: {
    backgroundColor: '#fff',
    borderRadius: 12,
    padding: 5,
    marginBottom: 20,
  },
  ride: {
    flexDirection: 'row',
    alignItems: 'center',
    padding: 15,
    borderBottomWidth: 1,
    borderBottomColor: '#f0f0f0',
  },
  rideInfo: {
    flex: 1,
    marginLeft: 15,
  },
  rideTitle: {
    fontSize: 16,
    fontWeight: '500',
  },
  rideDetails: {
    fontSize: 14,
    color: '#7f8c8d',
    marginTop: 3,
  },
});

export default HomeScreen;
