import React, { useState } from 'react';
import { View, Text, StyleSheet, ScrollView, Switch, TouchableOpacity } from 'react-native';
import Icon from 'react-native-vector-icons/MaterialCommunityIcons';
import FeatureCard from '../components/FeatureCard';

const HelmetScreen = () => {
  const [ledEnabled, setLedEnabled] = useState(true);
  const [sosSensitivity, setSosSensitivity] = useState(2);
  const [audioEnabled, setAudioEnabled] = useState(true);

  const sensitivityLabels = ["Low", "Medium", "High"];

  return (
    <View style={styles.container}>
      <View style={styles.header}>
        <Text style={styles.headerTitle}>Helmet Control</Text>
      </View>

      <ScrollView style={styles.content}>
        <View style={styles.helmetContainer}>
          <Icon name="helmet-safety" size={80} color="#3498db" style={styles.helmetIcon} />
          <Text style={styles.helmetName}>MotoMate Pro X3</Text>
          <View style={styles.statusContainer}>
            <View style={[styles.statusIndicator, styles.active]} />
            <Text style={styles.statusText}>Connected</Text>
          </View>
        </View>

        <Text style={styles.sectionTitle}>Features</Text>
        
        <View style={styles.featureContainer}>
          <FeatureCard 
            title="LED Indicators" 
            description="Control helmet LED indicators visibility"
            icon="led-on"
            color="#3498db"
            toggle
            value={ledEnabled}
            onValueChange={setLedEnabled}
          />

          <FeatureCard 
            title="SOS Detection" 
            description={`Crash detection sensitivity: ${sensitivityLabels[sosSensitivity]}`}
            icon="shield-alert"
            color="#e74c3c"
            slider
            value={sosSensitivity}
            onValueChange={setSosSensitivity}
            minimumValue={0}
            maximumValue={2}
            step={1}
          />

          <FeatureCard 
            title="Audio System" 
            description="Enable/disable helmet speakers"
            icon="volume-high"
            color="#27ae60"
            toggle
            value={audioEnabled}
            onValueChange={setAudioEnabled}
          />

          <TouchableOpacity style={styles.updateButton}>
            <Text style={styles.updateButtonText}>Check for Firmware Updates</Text>
          </TouchableOpacity>
        </View>

        <View style={styles.batteryContainer}>
          <Text style={styles.batteryTitle}>
            <Icon name="battery-70" size={20} color="#27ae60" /> Battery Status
          </Text>
          <View style={styles.batteryInfo}>
            <Text style={styles.batteryPercentage}>85%</Text>
            <Text style={styles.batteryEstimate}>~14 hours remaining</Text>
          </View>
          <View style={styles.batteryBar}>
            <View style={[styles.batteryLevel, { width: '85%' }]} />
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
  content: {
    flex: 1,
    paddingHorizontal: 20,
  },
  helmetContainer: {
    alignItems: 'center',
    marginTop: 20,
    marginBottom: 30,
  },
  helmetIcon: {
    marginBottom: 10,
  },
  helmetName: {
    fontSize: 22,
    fontWeight: '600',
    marginBottom: 5,
  },
  statusContainer: {
    flexDirection: 'row',
    alignItems: 'center',
  },
  statusIndicator: {
    width: 10,
    height: 10,
    borderRadius: 5,
    marginRight: 6,
  },
  active: {
    backgroundColor: '#2ecc71',
  },
  statusText: {
    fontSize: 16,
    color: '#2ecc71',
  },
  sectionTitle: {
    fontSize: 18,
    fontWeight: '600',
    marginBottom: 15,
    color: '#2c3e50',
  },
  featureContainer: {
    backgroundColor: '#fff',
    borderRadius: 12,
    padding: 15,
    marginBottom: 20,
  },
  updateButton: {
    backgroundColor: '#3498db',
    borderRadius: 8,
    padding: 15,
    alignItems: 'center',
    marginVertical: 10,
  },
  updateButtonText: {
    color: 'white',
    fontWeight: '600',
    fontSize: 16,
  },
  batteryContainer: {
    backgroundColor: '#fff',
    borderRadius: 12,
    padding: 15,
    marginBottom: 30,
  },
  batteryTitle: {
    fontSize: 16,
    fontWeight: '600',
    marginBottom: 15,
  },
  batteryInfo: {
    flexDirection: 'row',
    alignItems: 'center',
    justifyContent: 'space-between',
    marginBottom: 8,
  },
  batteryPercentage: {
    fontSize: 18,
    fontWeight: 'bold',
    color: '#27ae60',
  },
  batteryEstimate: {
    color: '#7f8c8d',
  },
  batteryBar: {
    height: 10,
    backgroundColor: '#ecf0f1',
    borderRadius: 5,
    overflow: 'hidden',
  },
  batteryLevel: {
    height: '100%',
    backgroundColor: '#27ae60',
    borderRadius: 5,
  },
});

export default HelmetScreen;
