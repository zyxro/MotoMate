import React from 'react';
import { View, Text, StyleSheet, Switch, Slider } from 'react-native';
import Icon from 'react-native-vector-icons/MaterialCommunityIcons';

const FeatureCard = ({ 
  title, 
  description, 
  icon, 
  color,
  toggle = false,
  slider = false,
  value,
  onValueChange,
  minimumValue,
  maximumValue,
  step
}) => {
  return (
    <View style={styles.card}>
      <View style={styles.header}>
        <View style={[styles.iconContainer, { backgroundColor: color + '20' }]}>
          <Icon name={icon} size={24} color={color} />
        </View>
        <View style={styles.titleContainer}>
          <Text style={styles.title}>{title}</Text>
          <Text style={styles.description}>{description}</Text>
        </View>
      </View>
      
      <View style={styles.controlContainer}>
        {toggle && (
          <Switch
            value={value}
            onValueChange={onValueChange}
            trackColor={{ false: '#ecf0f1', true: `${color}80` }}
            thumbColor={value ? color : '#bdc3c7'}
          />
        )}
        
        {slider && (
          <Slider
            style={styles.slider}
            value={value}
            onValueChange={onValueChange}
            minimumValue={minimumValue}
            maximumValue={maximumValue}
            step={step}
            minimumTrackTintColor={color}
            maximumTrackTintColor="#ecf0f1"
            thumbTintColor={color}
          />
        )}
      </View>
    </View>
  );
};

const styles = StyleSheet.create({
  card: {
    marginBottom: 15,
    borderBottomWidth: 1,
    borderBottomColor: '#f0f0f0',
    paddingBottom: 15,
  },
  header: {
    flexDirection: 'row',
    alignItems: 'center',
    marginBottom: 10,
  },
  iconContainer: {
    width: 40,
    height: 40,
    borderRadius: 8,
    justifyContent: 'center',
    alignItems: 'center',
    marginRight: 15,
  },
  titleContainer: {
    flex: 1,
  },
  title: {
    fontSize: 16,
    fontWeight: '600',
    color: '#2c3e50',
  },
  description: {
    fontSize: 14,
    color: '#7f8c8d',
    marginTop: 2,
  },
  controlContainer: {
    marginTop: 5,
    alignItems: 'flex-end',
  },
  slider: {
    width: '100%',
    height: 40,
  },
});

export default FeatureCard;
