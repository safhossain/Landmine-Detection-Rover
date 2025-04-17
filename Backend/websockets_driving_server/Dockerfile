FROM node:18

# Set the working directory inside the container
WORKDIR /websockets_driving_server

COPY package*.json ./

# Install dependencies
RUN npm install

COPY . .

EXPOSE 443

# Define the command to run your app
CMD ["node", "driving_main.js"]
