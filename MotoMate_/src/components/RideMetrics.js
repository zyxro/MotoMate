import React from 'react';
import { View, Text, StyleSheet } from 'react-native';
import Icon from 'react-native-vector-icons/MaterialCommunityIcons';

const formatDuration = (seconds) => {
  const hrs = Math.floor(seconds / 3600);
  const mins = Math.floor((seconds % 3600) / 60);
  const secs = seconds % 60;
  
  if (hrs > 0) {
    return `${hrs}h ${mins}m`;
  } else {
    return `${mins}m ${secs}s`;
  }
};

const RideMetrics = ({ distance, duration, speed }) => {
  return (
    <View style={styles.container}>
      <View style={styles.metricItem}>
        <Icon name="map-marker-distance" size={24} color="#3498db" style={styles.icon} />
        <View>
          <Text style={styles.value}>{distance} <Text style={styles.unit}>km</Text></Text>
          <Text style={styles.label}>Distance</Text>
        </View>
      </View>

      <View style={styles.separator} />

      <View style={styles.metricItem}>
        <Icon name="clock-outline" size={24} color="#e74c3c" style={styles.icon} />
        <View>
          <Text style={styles.value}>{formatDuration(duration)}</Text>
          <Text style={styles.label}>Duration</Text>
        </View>
      </View>

      <View style={styles.separator} />

      <View style={styles.metricItem}>
        <Icon name="speedometer" size={24} color="#27ae60" style={styles.icon} />
        <View>
          <Text style={styles.value}>{speed} <Text style={styles.unit}>km/h</Text></Text>
          <Text style={styles.label}>Speed</Text>
        </View>
      </View>
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    flexDirection: 'row',
    justifyContent: 'space-between',
    padding: 15,
    borderWidth: 1,
    borderColor: '#ecf0f1',
    borderRadius: 12,
    backgroundColor: '#f9f9f9',
  },
  metricItem: {
    alignItems: 'center',
    flexDirection: 'row',
  },
  icon: {
    marginRight: 10,
  },
  value: {
    fontSize: 18,
    fontWeight: 'bold',
    color: '#2c3e50',
  },
  unit: {
    fontSize: 14,
    fontWeight: 'normal',
    color: '#7f8c8d',
  },
  label: {
    fontSize: 12,
    color: '#7f8c8d',
  },
  separator: {
    width: 1,
    height: '80%',
    backgroundColor: '#ecf0f1',
  },
});

export default RideMetrics;
