import React from 'react';
import { View, Text, StyleSheet, FlatList, TouchableOpacity } from 'react-native';
import Icon from 'react-native-vector-icons/MaterialCommunityIcons';

const notifications = [
  {
    id: '1',
    title: 'Helmet Battery Low',
    message: 'Your helmet battery is at 15%. Please charge soon.',
    time: '10 min ago',
    type: 'warning',
    read: false,
  },
  {
    id: '2',
    title: 'Firmware Update Available',
    message: 'A new firmware update v2.1.3 is available for your helmet.',
    time: '2 hours ago',
    type: 'info',
    read: true,
  },
  {
    id: '3',
    title: 'Ride Summary',
    message: 'You completed a 15km ride yesterday. Great job!',
    time: '1 day ago',
    type: 'success',
    read: true,
  },
  {
    id: '4',
    title: 'Emergency Contact Updated',
    message: 'Your emergency contact information was successfully updated.',
    time: '3 days ago',
    type: 'info',
    read: true,
  }
];

const getIconForType = (type) => {
  switch(type) {
    case 'warning':
      return { name: 'alert-circle', color: '#e74c3c' };
    case 'info':
      return { name: 'information', color: '#3498db' };
    case 'success':
      return { name: 'check-circle', color: '#2ecc71' };
    default:
      return { name: 'bell', color: '#7f8c8d' };
  }
};

const NotificationsScreen = ({ navigation }) => {
  const renderNotification = ({ item }) => {
    const iconInfo = getIconForType(item.type);
    
    return (
      <TouchableOpacity 
        style={[styles.notificationItem, !item.read && styles.unread]} 
      >
        <View style={[styles.iconContainer, { backgroundColor: iconInfo.color + '20' }]}>
          <Icon name={iconInfo.name} size={24} color={iconInfo.color} />
        </View>
        <View style={styles.notificationContent}>
          <Text style={styles.notificationTitle}>{item.title}</Text>
          <Text style={styles.notificationMessage}>{item.message}</Text>
          <Text style={styles.notificationTime}>{item.time}</Text>
        </View>
        {!item.read && <View style={styles.unreadDot} />}
      </TouchableOpacity>
    );
  };

  return (
    <View style={styles.container}>
      <View style={styles.header}>
        <TouchableOpacity onPress={() => navigation.goBack()}>
          <Icon name="arrow-left" size={24} color="#333" />
        </TouchableOpacity>
        <Text style={styles.headerTitle}>Notifications</Text>
        <TouchableOpacity>
          <Text style={styles.markAllRead}>Mark all read</Text>
        </TouchableOpacity>
      </View>
      
      <FlatList
        data={notifications}
        renderItem={renderNotification}
        keyExtractor={item => item.id}
        contentContainerStyle={styles.list}
      />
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
    fontSize: 20,
    fontWeight: 'bold',
    color: '#2c3e50',
  },
  markAllRead: {
    fontSize: 14,
    color: '#3498db',
  },
  list: {
    padding: 20,
  },
  notificationItem: {
    flexDirection: 'row',
    backgroundColor: 'white',
    borderRadius: 12,
    padding: 15,
    marginBottom: 15,
    alignItems: 'flex-start',
    shadowColor: '#000',
    shadowOffset: { width: 0, height: 1 },
    shadowOpacity: 0.05,
    shadowRadius: 2,
    elevation: 1,
  },
  unread: {
    backgroundColor: '#f8fafd',
    borderLeftWidth: 3,
    borderLeftColor: '#3498db',
  },
  iconContainer: {
    width: 45,
    height: 45,
    borderRadius: 23,
    justifyContent: 'center',
    alignItems: 'center',
    marginRight: 15,
  },
  notificationContent: {
    flex: 1,
  },
  notificationTitle: {
    fontSize: 16,
    fontWeight: '600',
    color: '#2c3e50',
    marginBottom: 4,
  },
  notificationMessage: {
    fontSize: 14,
    color: '#7f8c8d',
    marginBottom: 8,
    lineHeight: 20,
  },
  notificationTime: {
    fontSize: 12,
    color: '#95a5a6',
  },
  unreadDot: {
    width: 10,
    height: 10,
    borderRadius: 5,
    backgroundColor: '#3498db',
    marginTop: 5,
  }
});

export default NotificationsScreen;
