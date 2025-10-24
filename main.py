import customtkinter as ctk
import tkinter as tk
import serial
import serial_connect as mySerial
import time
from datetime import datetime, timedelta
import threading

ctk.set_appearance_mode("light_gray")

#Color Theme:
ctk.set_default_color_theme("green")

#app class
class App(ctk.CTk):
    # Layout of the GUI will be written in the init itself
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)

        self.title("MeDispense APP") #sets the title

        self.geometry("960x550")
        self.configure(fg="#333333") #color

        for i in range(10): #This will configure a total of 10 columns for the whole interface
            self.grid_columnconfigure(i, weight=1)
        for j in range(1):
            self.grid_rowconfigure(j, weight=1)

        ######################################################################
        #Small Frame for user selection:
        self.user_frame = ctk.CTkFrame(self, bg_color="gray", fg_color="gray")
        self.user_frame.grid(row=0, rowspan=4, column=0, columnspan=4,  padx=20, pady=20, sticky='new')
        for i in range(4):
            self.user_frame.grid_columnconfigure(i, weight=1)

        self.user_frame.title = ctk.CTkLabel(self.user_frame, text="Select User:", text_color="black", font=("Arial", 18))
        self.user_frame.title.grid(row=0, column=0, padx=5, pady=20, sticky='nw')

        self.user_frame.add_user_lbl = ctk.CTkLabel(self.user_frame, text="Add User:", text_color="black", font=("Arial", 14))
        self.user_frame.add_user_lbl.grid(row=1, column=0, padx=5, pady=20, sticky='nw')

        self.user_frame.add_user_txt = ctk.CTkEntry(self.user_frame)
        self.user_frame.add_user_txt.grid(row=1, column=1, padx=5, pady=20, sticky='nw')

        self.user_frame.add_user_txt_save = ctk.CTkButton(self.user_frame, text='Save', font=("Arial", 14), command=self.save_user)
        self.user_frame.add_user_txt_save.grid(row=1, column=2, padx=5, pady=20, sticky='nw')

        self.user_list = []
        self.user_var= tk.StringVar(value='Pick a User:')
        self.user_frame.user_dropdown = ctk.CTkOptionMenu(self.user_frame, values=self.user_list, width=200,
                                                          variable=self.user_var, font=("Arial", 14))
        self.user_frame.user_dropdown.grid(row=2, column=0, columnspan=3, padx=5, pady=20, sticky='new')

        self.user_frame.clear_user = ctk.CTkButton(self.user_frame, text='Clear Data For This User',
                                                   font=("Arial",14), command=self.clear_user)
        self.user_frame.clear_user.grid(row=3, column=0, columnspan=2, padx=5, pady=20, sticky='w')

        self.user_frame.clear_all = ctk.CTkButton(self.user_frame, text='Clear All Data',
                                                   font=("Arial",14), command=self.clear_all)
        self.user_frame.clear_all.grid(row=3, column=1,columnspan=2, padx=5, pady=20, sticky='e')

        ################################################################################################################
        ################################################################################################################
        ################################################################################################################
        # Medication Selection Frame:
        self.medication_frame = ctk.CTkFrame(self, bg_color="gray", fg_color="gray")
        self.medication_frame.grid(row=0, rowspan=3, column=4, columnspan=7, padx=20, pady=20, sticky='new')

        self.medication_frame.title = ctk.CTkLabel(self.medication_frame, text="Medication Schedule",
                                                   text_color="black", font=("Arial", 18))
        self.medication_frame.title.grid(row=0, column=0, columnspan=2, padx=20, pady=20, sticky='nw')

        self.medications = ['Aspirin', 'Ibuprofen', 'B12', 'Vitamin D', 'Vitamin C'] #The user will be able to pick medications to assign to specific slots
        self.medication_vars = []
        self.time_vars = []

        med_var1 = tk.StringVar(value="Select Medication in Slot 1") #For each slot there is a different tupe of medical pill
        med_var2 = tk.StringVar(value="Select Medication in Slot 2")
        med_var3 = tk.StringVar(value="Select Medication in Slot 3")
        med_var4 = tk.StringVar(value="Select Medication in Slot 4")


        self.medication_frame.med1_dropdown = ctk.CTkOptionMenu(self.medication_frame, variable=med_var1,
                                                               values=self.medications, font=("Arial", 14))
        self.medication_frame.med1_dropdown.grid(row=1, column=0, sticky='ew', padx=20, pady=20)

        self.medication_frame.med2_dropdown = ctk.CTkOptionMenu(self.medication_frame, variable=med_var2,
                                                               values=self.medications, font=("Arial", 14))
        self.medication_frame.med2_dropdown.grid(row=2, column=0, sticky='ew', padx=20, pady=20)

        self.medication_frame.med3_dropdown = ctk.CTkOptionMenu(self.medication_frame, variable=med_var3,
                                                               values=self.medications, font=("Arial", 14))
        self.medication_frame.med3_dropdown.grid(row=1, column=2, sticky='ew', padx=20, pady=20)

        self.medication_frame.med4_dropdown = ctk.CTkOptionMenu(self.medication_frame, variable=med_var4,
                                                               values=self.medications, font=("Arial", 14))
        self.medication_frame.med4_dropdown.grid(row=2, column=2, sticky='ew', padx=20, pady=20)

        #Variables that hol the input time for each medication slot (when to dispense)
        time_var1 = tk.StringVar() #format in HH:mm
        time_var2 = tk.StringVar()
        time_var3 = tk.StringVar()
        time_var4 = tk.StringVar()

        self.medication_frame.time1_entry = ctk.CTkEntry(self.medication_frame, textvariable=time_var1, placeholder_text="HH:MM", width=200)
        self.medication_frame.time1_entry.grid(row=1, column=1, sticky='ew', padx=20, pady=20)

        self.medication_frame.time2_entry = ctk.CTkEntry(self.medication_frame, textvariable=time_var2, placeholder_text="HH:MM", width=200)
        self.medication_frame.time2_entry.grid(row=2, column=1, sticky='ew', padx=20, pady=20)

        self.medication_frame.time3_entry = ctk.CTkEntry(self.medication_frame, textvariable=time_var3, placeholder_text="HH:MM", width=200)
        self.medication_frame.time3_entry.grid(row=1, column=3, sticky='ew', padx=20, pady=20)

        self.medication_frame.time4_entry = ctk.CTkEntry(self.medication_frame, textvariable=time_var4, placeholder_text='HH:MM', width=200)
        self.medication_frame.time4_entry.grid(row=2, column=3, sticky='ew', padx=20, pady=20)

        self.start_button = ctk.CTkButton(self.medication_frame, text="Set Schedule", command=self.set_schedule)
        self.start_button.grid(row=3, column=0, columnspan=2, padx=20, pady=20, sticky='ew')

        ################################################################################################################
        ################################################################################################################
        ################################################################################################################
        ################################################################################################################

        #Messages to user:
        self.messages_frame = ctk.CTkFrame(self, bg_color="gray", fg_color="gray")
        self.messages_frame.grid(row=1, column=0, columnspan=10, padx=20, pady=20, sticky='sew')

        for i in range(10): #This will configure a total of 10 columns for the whole interface
            self.messages_frame.grid_columnconfigure(i, weight=1)

        self.messages_frame.txt = ctk.CTkTextbox(self.messages_frame, height=1)
        self.messages_frame.txt.grid(row=0, column=0, columnspan=10, padx=20, pady=20, sticky='ew')
        self.messages_frame.txt.insert("0.0", 'Messages will appear here!')

    def save_user(self):
        new_user = self.user_frame.add_user_txt.get()
        #if max number of users reached:
        if len(self.user_list)>=5:
            self.messages_frame.txt.delete("0.0", "10.0")
            self.messages_frame.txt.insert("0.0", 'You have reached the user limit for this device')
            return
        #add user to the scrolldown menu:
        elif new_user and new_user not in self.user_list:
            self.user_list.append(new_user)
            self.user_frame.user_dropdown.configure(values=self.user_list)
            self.messages_frame.txt.delete("0.0", "10.0")
            self.messages_frame.txt.insert("0.0",
                                           'You have successfully added a new user, now you can adjust their paramaters')
        elif new_user=='':
            self.messages_frame.txt.delete("0.0", "10.0")
            self.messages_frame.txt.insert("0.0",
                                           'User name cannot be empty')
        else:
            self.messages_frame.txt.delete("0.0", "10.0")
            self.messages_frame.txt.insert("0.0",
                                           'User name cannot be a duplicate')

    def set_schedule(self):
        # Retrieve and validate the time and medication for each slot
        meds = {}
        name = self.user_frame.user_dropdown.get()
        meds['0'] = [name, name, name, name]
        print(meds['0'])

        med1 = self.medication_frame.med1_dropdown.get()
        med2 = self.medication_frame.med2_dropdown.get()
        med3 = self.medication_frame.med3_dropdown.get()
        med4 = self.medication_frame.med4_dropdown.get()
        meds['1'] = [med1, med2, med3, med4]   #gets the medication name
        meds['2'] = [1, 2, 3, 4] #medication slot

        print(meds['2'])

        time1 = self.medication_frame.time1_entry.get()
        time2 = self.medication_frame.time2_entry.get()
        time3 = self.medication_frame.time3_entry.get()
        time4 = self.medication_frame.time4_entry.get()

        meds['3'] = [time1, time2, time3, time4]
        print(meds['3'])

        indices_to_remove = []
        for j in range(len(meds['3'])):
            if not self.validate_time(meds['3'][j]):
                indices_to_remove.append(j)  #collects indices of invalid times

        #Remove invalid entries from all lists
        for index in sorted(indices_to_remove, reverse=True):
            for key in meds:
                meds[key].pop(index)

        # Send to serial:
        send_data_to_c_program(meds['0'],meds['1'], meds['2'], meds['3'])
        self.messages_frame.txt.delete("0.0", "10.0")
        self.messages_frame.txt.insert("0.0",
                                       f"You have successfully added new parameters for {meds['0'][0]}")

        for n in range(len(meds['0'])):
            threading.Thread(target=self.schedule_notification, args=(meds['0'], meds['1'][n], meds['3'][n])).start()

    def validate_time(self, time_str):
        try:
            datetime.strptime(time_str, "%H:%M")
            return True
        except ValueError:
            return False

    import time
    from datetime import datetime, timedelta

    def schedule_notification(self, user_name, medication, time_str):
        target_time = datetime.strptime(time_str, "%H:%M").time() #parses the time into the right format
        now = datetime.now()

        target_datetime = datetime.combine(now.date(), target_time) #calculates the target date time

        #if the target time has already passed today, schedule it for the next day
        if target_datetime < now:
            target_datetime += timedelta(days=1)

        wait_time = (target_datetime - now).total_seconds() #time to wait
        time.sleep(wait_time)

        # Display the message after waiting
        self.messages_frame.txt.delete("0.0", "10.0")
        self.messages_frame.txt.insert("0.0", f"It's time for {user_name[0]} to take {medication}!")

    def clear_user(self):
        username = self.user_frame.user_dropdown.get()
        message = f"clear_user,{username}" #this will clear any data related to the user
        send_to_c_program(message)
        print('Will clear user parameters')

    def clear_all(self):
        message = 'clear' #This will clear all the data in the arduino
        send_to_c_program(message)
        print("Will clear all parameters")

def send_to_c_program(message):
    usb_port = 'COM4'
    ser = serial.Serial(usb_port, 9600, timeout=1)
    time.sleep(2) #wait for the connection to establish
    ser.write((str(message)+"\n").encode())

def send_data_to_c_program(user_name, med_name, med_slot, time_str):
    usb_port = 'COM4'
    ser = serial.Serial(usb_port, 9600, timeout=1)
    time.sleep(1)  # Wait for the connection to establish
    message = {}
    for i in range(len(user_name)): #to arrange in the form [username, med_slot, time]
        i_string = str(i)
        med_slot_str = str(med_slot[i])
        message[i_string] = [user_name[i], med_name[i], med_slot_str, time_str[i]]
        message_str = ",".join(message[i_string])
        print(message_str)

        ser.write((message_str + "\n").encode()) #write encoded message to serial
        time.sleep(1) #allows some time for the arduino to receive the message and process it

    # Close the serial connection
    ser.close()

if __name__ == "__main__":
    app = App()
    # Used to run the application
    app.mainloop()