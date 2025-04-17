FROM node:18

# Set the working directory inside the container
WORKDIR /rover_to_node_server

COPY package*.json ./

# Install dependencies
RUN npm install

COPY . .

EXPOSE 3002

# Define the command to run your app
CMD ["node", "publisher.js"]
